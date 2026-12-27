# STM32 固件

Day 02 的 CMake 主机目标可在 Windows 或 WSL Ubuntu 中构建和运行。STM32F411 固件继续使用现有 Keil 工程。

如需在板端复用这个模块，在独立的 Keil 工程中加入 `core/src/clamp.c`，并把 `core/include` 加到头文件搜索路径。Keil 会将相同 C 源码编译为 STM32 可执行的目标代码。
