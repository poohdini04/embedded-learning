# Day 04｜环形缓冲、消息池与非阻塞 UART

1. [实验一 · 环形缓冲](Exp01_Ring_Buffer/README.md)。在 PC 写一个可移植的 SPSC 字节环。
2. [实验二 · 固定消息池](Exp02_Message_Pool/README.md)。在 PC 实现固定块的借出、归还和耗尽处理。
3. [实验三 · 非阻塞 UART](Exp03_UART_BSP/README.md)。在 Keil 中接入实验一的环形缓冲，自己完成中断收发和错误恢复。

前两个实验用 WSL Ubuntu、GCC、CMake 和 CTest。每个工程附一项真实验收，用 TODO 返回值提供起点。构建能通过，测试在对应功能写好前会报告失败。完成 Day 04 时，两套主机工程合计至少覆盖 10 个用例。

UART 工程使用 STM32F411RETx、Keil Arm Compiler 5 和 ST-Link/SWD。串口复用旧工程的 USART1，配置为 115200、8N1。先做单字节接收，再做缓冲和异步发送。
