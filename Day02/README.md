# Day 02｜CMake、静态库与主机测试

学习笔记和配图已整理到单独的文档。 [Day 02 学习笔记](docs/day2/notes.md)

## Windows

Windows 一键构建预设需要 CMake 3.25 或更新版本，以及 MinGW GCC 和 Make。

```powershell
cd C:\embedded-learning\Day02
cmake --workflow --preset qt-debug
```

`qt-debug` 使用 Qt Creator 之前配置的 MinGW 7.3。命令依次配置工程、构建 `core` 静态库和 `host_test.exe`，最后用 CTest 运行测试。用 `qt-release` 可以验证 Release 构建。生成文件分别在 `build/qt-debug/` 和 `build/qt-release/`。

## WSL Ubuntu

从 Windows PowerShell 执行 `wsl -d Ubuntu-22.04`，然后在 Ubuntu 终端运行：

```bash
cd /mnt/c/embedded-learning/Day02
cmake -S . -B build/wsl-debug -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/wsl-debug
ctest --test-dir build/wsl-debug --output-on-failure
```

在 WSL 中，Windows 的 `C:\` 盘从 `/mnt/c` 访问。这里用 Ubuntu 的 GCC 和 Make，构建目录是 `build/wsl-debug/`。编辑源码后，重新运行最后两条命令即可编译和测试。可以运行 `./build/wsl-debug/host_test/host_test` 直接查看主机测试输出。

## 写代码从这里开始

| 内容 | 位置 |
|---|---|
| 可移植 C 模块实现 | [core/src/clamp.c](core/src/clamp.c) |
| 对外接口 | [core/include/clamp.h](core/include/clamp.h) |
| 主机测试入口 | [host_test/main.c](host_test/main.c) |
| STM32 工程如何复用模块 | [firmware/README.md](firmware/README.md) |

先运行一次测试。然后在 `host_test/main.c` 为输入正好落在下边界或上边界的情况各加一个检查，再运行同一条命令。

## 分开运行 CMake 的三个阶段

```powershell
cmake --preset qt-debug
cmake --build --preset qt-debug
ctest --preset qt-debug
```

`CMakeUserPresets.json` 保存本机 Qt 工具链路径。其他机器或全新检出的仓库可以使用 `cmake --workflow --preset host-debug` 和 `host-release`，这两个预设从 PATH 找 MinGW 编译器和 Make。
