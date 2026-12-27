# Day 02｜CMake、静态库与主机测试

在 Windows PowerShell 或 CMD 中运行。这个工程需要 CMake 3.25 或更新版本，以及 MinGW GCC 和 Make。

```powershell
cd C:\embedded-learning\Day02
cmake --workflow --preset qt-debug
```

`qt-debug` 使用 Qt Creator 之前配置的 MinGW 7.3。命令依次配置工程、构建 `core` 静态库和 `host_test.exe`，最后用 CTest 运行测试。用 `qt-release` 可以验证 Release 构建。生成文件分别在 `build/qt-debug/` 和 `build/qt-release/`。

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
