# 黑白棋（Reversi）- C++ 控制台版

这是一个基于 **C++20 + CMake** 的黑白棋（Reversi/Othello）项目，当前为控制台版本。

## 功能概览

- 主菜单：开始游戏 / 退出游戏
- 模式：
  - **PvP**（双人同机轮流落子）
  - **PvE**（人机对战）
- AI 难度：
  - 简单：随机合法落子
  - 中级：一层贪心评估
  - 高级：Minimax + Alpha-Beta 剪枝
- 开局配置：
  - 支持玩家自行选择棋子颜色（黑先 / 白后）
- 对局控制：
  - `空格`：暂停 / 继续
  - `Esc`：退出当前对局并返回主菜单

## 目录结构

```text
.
├─ src/                  # 核心源代码（棋盘规则、玩家、AI、游戏流程）
├─ build/                # 本地构建输出目录（可执行文件等）
├─ out/                  # Visual Studio/CMake 生成目录
├─ CMakeLists.txt        # CMake 构建脚本
└─ CMakeSettings.json    # Visual Studio CMake 配置
```

## 开发环境

- Windows
- Visual Studio 2026
- C++ 工作负载（Desktop development with C++）
- CMake（VS 内置 CMake 工具即可）

## 在 Visual Studio 2026 中构建运行

1. 打开 VS 2026，选择 **File > Open > Folder**，打开本项目目录。
2. 等待 CMake 配置完成。
3. 启动目标选择 `ReversiConsole.exe`。
4. 点击 **Build All** 或 **重新生成全部**。
5. 按 `Ctrl+F5` 运行。

## 命令行构建（可选）

如果本机命令行可用 `cmake`：

```bash
cmake -S . -B build
cmake --build build --config Release
```

可执行文件一般位于：

- `build/ReversiConsole.exe`（命令行构建）
- `out/build/x64-Debug/ReversiConsole.exe`（VS 默认 Debug）

## 基本玩法

- 输入坐标落子：
  - 字母数字格式：`D3`
  - 行列数字格式：`3 4`
- 黑棋先手。
- 若当前方无合法落子，将自动跳过回合。
- 双方都无合法落子或棋盘填满时，对局结束并统计胜负。
