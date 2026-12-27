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
