# Dead Space (2023) · DualSense + DLSS

[中文](#中文) · [English](#english)

## 中文

这是 Windows 上《Dead Space》(2023 重制版) 的本地模组整合方案。Steam 库直接启动即可使用，无需单独的手柄服务、计划任务或启动脚本。

### 功能

- **DualSense 自适应扳机**：沿用原作者 v1.0.1 的八种武器编号和 L2/R2 效果，包括切枪、空弹、松开瞄准与接触光束蓄力的变化。游戏的武器状态决定当前配置，实体手柄的 HID 读数用于触发该配置。
- **DLSS 与帧生成**：使用独立发布的 DeadSpaceFix 1.2。在游戏内开启 DLSS 后，按 **F8** 调整设置。可用功能及倍率取决于 NVIDIA GPU、驱动和游戏设置。
- **验证范围**：Windows x64、Steam 版、USB DualSense。蓝牙路径沿用上游实现，实际手感及其他商店版本未完整验证。

### 安装

1. 关闭游戏。备份游戏目录已有的模组加载器和 DLSS 文件。若旧 DualSensitive 的卸载程序仍在，先卸载旧版，避免它以后删除新安装的同名文件。
2. 从 [DeadSpaceFix #163](https://www.nexusmods.com/deadspace2023/mods/163) 获取 1.2 并按其说明安装到 `Dead Space.exe` 所在目录。保留 `DeadSpaceFix/streamline/` 的目录结构。
3. 编译此仓库，或使用你自行取得的本项目构建产物。将 `build/dualsense-native.dll` 放进 `DeadSpaceFix/mods/`。该目录只保留一份 DualSensitive 插件。旧版和本版共用名为 `dinput8.dll` 的加载入口，游戏根目录应使用 DeadSpaceFix 的版本。
4. 连接手柄，正常从 Steam 库启动。若你改过 DeadSpaceFix 的配置，确认 `%LOCALAPPDATA%/DeadSpaceFix1/DeadSpaceFix.ini` 的 `[Mods]` 下没有将 `Load` 设为 `0`。
5. 进入存档，切换武器并按住 L2，再扣 R2 比较反馈。按 F8 检查 DLSS 设置。排查时可查看 `%LOCALAPPDATA%/DeadSpaceFix1/` 下的 `DualSensitive-native.log` 和 `DeadSpaceFix.log`。
6. 拆除本项目时，退出游戏并移除 `DeadSpaceFix/mods/dualsense-native.dll`。要同时撤掉 DLSS 部分，按 DeadSpaceFix 的卸载说明恢复文件。

### 从源码编译

在安装了 Visual Studio C++ Build Tools、x64 工具链及 Windows SDK 的电脑上运行 `build.cmd`。脚本生成 `build/dualsense-native.dll`，并执行八种武器的效果报文、换枪、空弹、松开瞄准和蓄力切换测试。

## English

A Windows integration for **Dead Space (2023)** that combines DualSense adaptive triggers with DeadSpaceFix DLSS and frame generation. Launch from your Steam Library. No separate controller service, scheduled task, or launch script is required.

### Features

- **DualSense adaptive triggers.** Uses the original v1.0.1 weapon IDs and eight sets of L2/R2 profiles, including weapon changes, empty magazines, aim release, and Contact Beam charge transitions. The game's weapon state selects the profile. Physical HID readings drive trigger input.
- **DLSS and frame generation.** Provided by the separately distributed DeadSpaceFix 1.2. Enable DLSS in the game and press **F8** for its settings. Availability depends on your NVIDIA GPU, drivers, and game settings.
- **Test coverage.** Windows x64, Steam, and a wired USB DualSense. Bluetooth uses the upstream transport and has limited hands-on validation. Other storefront builds have not been fully tested.

### Installation

1. Close the game and back up existing mod loaders and DLSS files. If the original DualSensitive uninstaller is still registered, uninstall it first so it cannot remove shared filenames later.
2. Download 1.2 from [DeadSpaceFix #163](https://www.nexusmods.com/deadspace2023/mods/163) and follow its installation instructions next to `Dead Space.exe`. Keep its `DeadSpaceFix/streamline/` directory intact.
3. Build this repository or obtain its compiled plugin. Copy `build/dualsense-native.dll` to `DeadSpaceFix/mods/`. Keep only one DualSensitive plugin in a scanned directory. The `dinput8.dll` next to the game must be the DeadSpaceFix loader because both original mods use that filename.
4. Connect the controller and launch from Steam. If you customized DeadSpaceFix, make sure `[Mods]` in `%LOCALAPPDATA%/DeadSpaceFix1/DeadSpaceFix.ini` does not set `Load=0`.
5. Load a save, change weapons, and hold L2 while pressing R2 to compare feedback. Press F8 to check DLSS settings. Logs are `DualSensitive-native.log` and `DeadSpaceFix.log` in `%LOCALAPPDATA%/DeadSpaceFix1/`.
6. To remove this plugin, close the game and remove `DeadSpaceFix/mods/dualsense-native.dll`. Follow the DeadSpaceFix uninstall instructions if you also want to remove its DLSS components.

### Build from source

Install Visual Studio C++ Build Tools with the x64 toolchain and Windows SDK, then run `build.cmd`. It produces `build/dualsense-native.dll` and runs tests covering all eight weapon reports, weapon changes, empty magazines, aim release, and charged shots.

## Credits and licenses · 致谢与许可

Based on [Thanos Petsas's DualSensitive v1.0.1](https://github.com/tpetsas/dead-space-dualsense-mod/releases/tag/v1.0.1), commit `2e479dd6acd78cf7a7f13a3c88741de85080bfb3`. The repository includes the matching DualSensitive and MinHook source dependencies and their license notices. DeadSpaceFix remains a separate upstream download. This repository contains source code and build tests. Game files, NVIDIA binaries, proprietary DeadSpaceFix binaries, and installers are distributed separately by their respective owners.

本仓库保留 DualSensitive 和 MinHook 的上游许可。游戏文件、NVIDIA DLL 和 DeadSpaceFix 二进制由各自上游提供。
