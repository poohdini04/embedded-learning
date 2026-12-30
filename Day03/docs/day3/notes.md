# Day 03｜中断、临界区与软件实时性

STM32F411RETx · Keil MDK-ARM · 4 个独立实验

## 1. 中断向量表与 NVIC

向量表保存初始栈指针和各异常处理函数的入口，每个表项占 4 字节。向量表基址由启动映射或 `SCB->VTOR` 确定，并需满足对齐要求。工程在启动汇编中定义向量表。CPU 接受某个异常时，按异常编号取出处理函数入口。外部 IRQ 由 NVIC 管理，系统异常由 Cortex-M4 的异常机制处理。

| 寄存器 | 所属模块 | CMSIS 中的定义 | 作用 |
|---|---|---|---|
| `ISER` | NVIC | 8 个 32 位寄存器 | 每个位使能对应的外部 IRQ |
| `ICER` | NVIC | 8 个 32 位寄存器 | 每个位关闭对应的外部 IRQ |
| `AIRCR` | SCB | 1 个 32 位寄存器 | `PRIGROUP[10:8]` 选择中断优先级分组 |
| `IPR` | NVIC | 240 个 8 位字段 | STM32F411 用高 4 位编码各已实现外部 IRQ 的优先级 |

外部引脚事件可以经 EXTI 检测边沿，也可以由软件触发。EXTI 的中断屏蔽和挂起状态参与生成送往 NVIC 的请求。具体的外设 IRQ 和向量位置见芯片参考手册。 [RM0383](https://www.st.com/resource/en/reference_manual/rm0383-stm32f411xce-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=203)

![EXTI 边沿检测、挂起和中断请求通路](assets/exti-request-path.jpg)

## 2. 抢占优先级、响应优先级和分组

- **抢占优先级**决定新来的中断能否打断当前处理函数。数值越小，紧迫性越高。
- **响应优先级**也称子优先级，决定抢占优先级相同、同时挂起的中断先服务哪一个。相同抢占优先级的处理函数依次执行。
- 两级优先级都相同时，异常编号较小的先服务。可配置优先级编码为 0–15，Reset、NMI 和 HardFault 使用固定优先级。 [PM0214 异常模型](https://www.st.com/resource/en/programming_manual/dm00046982-stm32-cortex-m4-mcus-and-mpus-programming-manual-stmicroelectronics.pdf#page=39)

| HAL 分组 | `AIRCR.PRIGROUP` | 抢占优先级字段 | 响应优先级字段 |
|---:|---|---|---|
| 0 | `111` | 0 位 | 4 位 `[7:4]` |
| 1 | `110` | 1 位 `[7]` | 3 位 `[6:4]` |
| 2 | `101` | 2 位 `[7:6]` | 2 位 `[5:4]` |
| 3 | `100` | 3 位 `[7:5]` | 1 位 `[4]` |
| 4 | `011` | 4 位 `[7:4]` | 0 位 |

工程通常在初始化时统一设置一次分组。以下是假设四个中断同时挂起的**分组 2** 理论示例。RTC 唤醒和 EXTI1 可以抢占 EXTI0 或 SysTick。

| 外设 | CMSIS IRQn | 自然优先级 | 抢占 | 响应 | 执行顺序 |
|---|---:|---:|---:|---:|---:|
| EXTI1 | 7 | 14 | 2 | 0 | 1 |
| RTC 唤醒 | 3 | 10 | 2 | 1 | 2 |
| SysTick | -1 | 6 | 3 | 0 | 3 |
| EXTI0 | 6 | 13 | 3 | 0 | 4 |

Day 03 实验使用分组 4。TIM2 每 10 ms 更新，TIM3 每 1 ms 更新。同为优先级 5 时，TIM3 等 TIM2 结束。TIM3 设为优先级 2 时，可以抢占优先级 5 的 TIM2。Keil Watch 中用 `tim3_seen_phase` 观察两组顺序，TIM2 的 `__NOP()` 循环用于拉长观察窗口。

## 3. 异常状态、尾链和异常返回

- **非活动**表示该异常既未挂起也未在执行。**挂起**表示等待服务。**活动**表示处理已经开始，包括暂时被更高优先级异常抢占的时段。
- **尾链**发生在当前处理函数结束且已有能立刻执行的挂起异常时。CPU 复用已保存的栈帧，直接进入下一个处理函数。
- **延迟到达**发生在低优先级异常正在进入时，更高优先级异常到来。CPU 改为先处理更高优先级异常。
- **异常返回**发生在处理程序模式下把有效的 `EXC_RETURN` 装入 PC 时。常见指令是 `BX LR`，也可能通过加载 PC 的 `POP`、`LDM` 或以 PC 为目标的 `LDR` 触发。 [PM0214 异常进入与返回](https://www.st.com/resource/en/programming_manual/DM00046982-.pdf#page=42)

定时器 IRQ 入口调用 `HAL_TIM_IRQHandler()`，HAL 处理更新标志后进入用户的 `HAL_TIM_PeriodElapsedCallback()`。调试时可以用 Watch 读取回调和主程序记录的变量。

## 4. 共享计数、原子性与临界区

原子操作对相关执行者表现为不可分割的整体。主程序和中断共享 `counter` 时，自增会分成读、改、写。中断如果在读写之间更新变量，主程序恢复后可能用旧值覆盖它的更新。`volatile` 要求保留变量访问，临界区将一次完整的更新保护起来。

临界区是访问共享资源时需要互斥的一小段代码。进入前用 `__get_PRIMASK()` 保存状态，再用 `__disable_irq()` 置位 PRIMASK。完成后用 `__set_PRIMASK()` 恢复原状态。 `__enable_irq()` 会直接清除 PRIMASK 的屏蔽位。

| 寄存器 | 作用 |
|---|---|
| `PRIMASK` | 置位后屏蔽可配置优先级的异常，NMI 和 HardFault 仍可响应 |
| `BASEPRI` | 设置阈值，屏蔽相同或更低紧迫性的可配置异常 |
| `FAULTMASK` | 屏蔽范围更广，NMI 仍可响应 |
| `CONTROL` | 控制线程模式权限、栈选择及浮点上下文状态 |

![异常屏蔽与控制寄存器对比](assets/exception-mask-registers.png)

PRIMASK 取 0 时解除这一层屏蔽，取 1 时启用屏蔽。 [PM0214 特殊寄存器](https://www.st.com/resource/en/programming_manual/pm0214-stm32-cortexm4-mcus-and-mpus-programming-manual-stmicroelectronics.pdf#page=24)

## 5. 四个实验与记录口径

| 实验 | 当前代码与观察点 |
|---|---|
| 中断优先级与嵌套 | 用 TIM2 的阶段和 TIM3 首次观察到的值核对两组抢占顺序 |
| 共享资源竞争与临界区 | 主程序与 TIM3 自增共享计数，在短临界区取一致快照。当前代码保留无保护自增基线，主程序自增的保护组待对比 |
| ISR 事件投递 | TIM3 只投递事件，容量为 8，满载时记丢弃。主循环取事件并记录处理数 |
| DWT 性能测量 | 用 `WORK_IN_ISR` 切换业务位置，围绕 TIM3 的 HAL 分发测周期，记录 1000 个样本中的最大值 |

DWT 耗时等于周期差除以内核频率。主频为 16 MHz 时，周期数除以 16 得微秒数。抢占读数、丢计数和两组 DWT 周期由板上实验填写。

## 项目入口

- [Day 03 工程索引](../../README.md)
- [实验一 · 中断优先级与嵌套](../../Exp01_IRQ_Priority/README.md)
- [实验二 · 共享资源竞争与临界区](../../Exp02_Critical_Section/README.md)
- [实验三 · ISR 事件投递](../../Exp03_ISR_Events/README.md)
- [实验四 · DWT 性能测量](../../Exp04_DWT_Timing/README.md)
