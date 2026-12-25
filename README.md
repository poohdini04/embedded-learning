# 嵌入式软件学习

## Day 01｜STM32F411 启动、内存布局与性能分析

今天梳理了 Cortex-M4 总线、内核寄存器、异常向量表，以及从复位到 `main()` 的启动链。结合 `startup_stm32f411xe.s`、`system_stm32f4xx.c` 和 `main.c`，整理了时钟计算、Flash/SRAM 布局与 Map 文件的读法。

- 完成 Keil 实验工程。可以观察初始栈指针、复位入口和四类变量地址。
- 实现 PA9 的 DWT 基准，对比 `HAL_GPIO_WritePin()` 和直接写 `BSRR`，每种方法重复三次。
- 使用 Arm Compiler 5.06 验证 `Day01_O0`、`Day01_O2` 均可构建，两个目标均为 0 错误、0 警告。
- 整理 Day 01 学习笔记，保留向量表、启动流程和内存布局等七张配图。

| 本机编译结果 | `-O0` | `-O2` |
|---|---:|---:|
| Flash 加载区域 | 2460 字节 | 2000 字节 |
| RAM 静态占用 | 1096 字节 | 1096 字节 |

真机启动读数和 DWT 周期数据待记录。

- [Day 01 学习笔记](docs/day1/notes.md)
- [Day 01 工程与实操步骤](Day01_Core_Analysis/README.md)
- [Keil 工程文件](Day01_Core_Analysis/MDK-ARM/Day01_Core_Analysis.uvprojx)
