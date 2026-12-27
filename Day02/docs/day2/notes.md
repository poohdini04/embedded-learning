# Day 02｜CMake、静态库与主机测试

2026-12-27 · Windows Qt MinGW / WSL Ubuntu 22.04

## 1. 从 C 源码到可执行文件

C 源码经过预处理、编译和汇编生成目标文件。链接器接收目标文件和库，解析符号引用并生成可执行文件。平时用 `gcc` 构建时，GCC 驱动会协调这些步骤。

![从 C 源码到可执行文件的阶段](assets/c-compilation-stages.png)

图以 Linux 的 ELF 为例。ELF 是可执行与可链接格式，可以表示可重定位目标文件、共享库和可执行文件。交叉编译时，编译器在主机上运行，产物针对另一个平台或指令集。

## 2. GCC、Make 和 CMake 各做什么

- GCC 工具链负责把 C 源码编译成目标文件，并通过链接器 `ld` 等工具把目标文件和库组合起来。
- Make 根据 Makefile 中的目标、命令和依赖关系执行构建。构建规则可以统一编译参数，也可以定义清理和测试等目标。
- CMake 根据 `CMakeLists.txt` 和选定的生成器生成构建规则。本工程在 WSL 选 Unix Makefiles，在 Windows 选 MinGW Makefiles。

![使用 CMake、Make 和 GCC 构建工程的过程](assets/cmake-make-gcc.png)

增量构建会复用仍有效的产物。例如只改 `core/src/clamp.c` 时，通常会重新编译 `clamp.c`，更新 `libcore.a` 并重新链接 `host_test`。`host_test/main.c` 的源文件和头文件依赖都保持原样，因此可以复用原有的 `main.c.o`。

## 3. 目标文件、静态库和动态库

`.o` 是编译生成的目标文件，里面有机器指令和符号等信息。`ar` 可以把一个或多个目标文件归档成 `.a` 静态库。Linux 的共享库通常以 `.so` 结尾，由动态加载器加载。

![静态库和动态库对比](assets/static-and-shared-libraries.png)

![目标文件与静态库对比](assets/object-file-and-archive.png)

本项目把 `clamp.c.o` 归档到 `libcore.a`，再让 `host_test` 链接它。在 WSL 可用以下命令检查归档成员和符号。

```bash
ar t build/wsl-debug/core/libcore.a
nm -g --defined-only build/wsl-debug/core/libcore.a
```

在 Keil 复用这个模块时，使用同一份 C 源码重新编译为 STM32 目标代码。

## 4. CMake 目标和依赖

根目录的 `CMakeLists.txt` 使用 `cmake_minimum_required(VERSION 3.22)` 支持 Ubuntu 自带的版本。它用 `project(... LANGUAGES C)` 声明 C 工程，用 `enable_testing()` 打开测试支持，再通过 `add_subdirectory()` 读取 `core` 和 `host_test` 子目录里的构建定义。

![Day 02 根目录的 CMakeLists.txt](assets/root-cmakelists.png)

`core/CMakeLists.txt` 定义 `core` 静态库，将 `include` 设为 `PUBLIC`。因此 `host_test` 链接 `core` 之后，也能找到 `clamp.h`。`host_test/CMakeLists.txt` 创建测试程序，用 `add_test()` 注册给 CTest。

| 关键字 | 目标自身使用 | 作为使用要求传给直接使用它的目标 |
|---|---|---|
| `PRIVATE` | 是 | 否 |
| `PUBLIC` | 是 | 是 |
| `INTERFACE` | 否 | 是 |

![CMake 目标依赖范围](assets/cmake-dependency-visibility.png)

## 5. 本地验证

- WSL Ubuntu 下生成了 `libcore.a`，`host_test` 的 CTest 检查通过。
- Windows 的 Qt MinGW Debug 和 Release 构建及测试通过。
- Keil 上板复用与 ARM GCC 交叉编译属于进阶实验。
