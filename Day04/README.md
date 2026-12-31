# Day 04｜环形缓冲、消息池与非阻塞 UART

- [实验一 · 环形缓冲](Exp01_Ring_Buffer/README.md)
- [实验二 · 固定消息池](Exp02_Message_Pool/README.md)
- [实验三 · 非阻塞 UART](Exp03_UART_BSP/README.md)
- [Day 04 学习笔记](docs/day4/notes.md)

前两个实验用 WSL Ubuntu、GCC、CMake 和 CTest，README 附构建命令。环形缓冲的现有用例检查首次入环，消息池的用例检查借出、耗尽、载荷读写、非法槽号、重复归还和复用。

UART 工程使用 STM32F411RETx、Keil Arm Compiler 5 和 ST-Link/SWD。串口为 USART1、115200、8N1，上板后可先检查单字节回显，再记录压力发送时的入环、丢弃和 ORE 计数。
