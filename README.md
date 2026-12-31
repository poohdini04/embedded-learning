# 嵌入式软件学习

## Day 01｜STM32F411 启动、内存布局与性能分析

今天梳理了 Cortex-M4 总线、内核寄存器、异常向量表，以及从复位到 `main()` 的启动链。结合 `startup_stm32f411xe.s`、`system_stm32f4xx.c` 和 `main.c`，整理了时钟计算、Flash/SRAM 布局与 Map 文件的读法。

- 完成 Keil 实验工程。可以观察初始栈指针、复位入口和四类变量地址。
- 整理 Day 01 学习笔记，保留向量表、启动流程和内存布局等七张配图。


- [Day 01 学习笔记](Day01/docs/day1/notes.md)
- [Day 01 工程与实操步骤](Day01/Day01_Core_Analysis/README.md)
- [Keil 工程文件](Day01/Day01_Core_Analysis/MDK-ARM/Day01_Core_Analysis.uvprojx)

## Day 02｜CMake、静态库与主机测试

- 建立 `core` 静态库和 `host_test` 主机测试，以可移植的 `clamp_i32()` 练习 CMake 目标依赖。STM32 固件继续使用 Keil。
- 验证 Windows Qt MinGW 的 Debug、Release 以及 WSL Ubuntu 的 Debug 构建。三套配置的 CTest 均通过。
- 整理 C 编译与链接、静态库、增量构建和 CMake 依赖范围的学习笔记，附 6 张图。

- [Day 02 工程与构建步骤](Day02/README.md)
- [Day 02 学习笔记](Day02/docs/day2/notes.md)

## Day 03｜中断、临界区与软件实时性

- 将 NVIC 抢占与嵌套、共享计数、ISR 事件投递和 DWT 测时拆成 4 个独立的 Keil 工程，每个工程都有自己的操作说明。
- 代码包含双定时器观察、无保护计数基线和一致快照、有界事件计数，以及 DWT 的两种业务执行模式。
- 学习笔记记录了向量表、优先级分组、异常状态和临界区。真机实验数据按实测填写。

- [Day 03 工程与实操步骤](Day03/README.md)
- [Day 03 学习笔记](Day03/docs/day3/notes.md)

## Day 04｜环形缓冲、消息池与非阻塞 UART

- 实现 SPSC 字节环和固定块消息池，并保留 WSL 的 CMake 与 CTest 工程。
- STM32F411 的 USART1 实验将中断接收接入字节环，使用中断发送做异步回显，分别记录环满丢弃和硬件错误。
- 整理了 UART 模式、环形缓冲满空判定、消息池与 ORE 的学习笔记，附 2 张图。串口真机结果按实测补记。

- [Day 04 工程与实操步骤](Day04/README.md)
- [Day 04 学习笔记](Day04/docs/day4/notes.md)
