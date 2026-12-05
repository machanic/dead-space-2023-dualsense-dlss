# Dead Space (2023) · DualSense + DLSS

[中文](#中文) · [English](#english)

## 中文

这是 Windows 上《Dead Space》(2023 重制版) 的本地模组整合方案。Steam 库直接启动即可使用，无需单独的手柄服务、计划任务或启动脚本。

### 功能

- **DualSense 自适应扳机**：沿用原作者 v1.0.1 的八种武器编号和 L2/R2 效果，包括切枪、空弹、松开瞄准与接触光束蓄力的变化。游戏的武器状态决定当前配置，实体手柄的 HID 读数用于触发该配置。
- **DLSS 与帧生成**：使用独立发布的 DeadSpaceFix 1.2。在游戏内开启 DLSS 后，按 **F8** 调整设置。可用功能及倍率取决于 NVIDIA GPU、驱动和游戏设置。
- **验证范围**：Windows x64、Steam 版、USB DualSense。蓝牙路径沿用上游实现，实际手感及其他商店版本未完整验证。

### 为什么要做这个整合版

原版 DualSensitive 和 DeadSpaceFix 都把自己的加载器命名为 `dinput8.dll`，并放在 `Dead Space.exe` 旁边。后安装的模组会覆盖先安装的加载器，于是可能出现扳机有阻力但 F8 不再打开，或 DLSS 帧生成可用但扳机没有反馈。本项目保留 DeadSpaceFix 的加载器，让它加载重新编译的 DualSense 插件。两个功能可通过 Steam 库一起启动。

### 安装 Windows 11 x64 预编译版

1. 退出游戏。如果已安装 **DeadSpaceFix 1.2**，直接跳到第 2 步。首次安装时，从 [DeadSpaceFix #163](https://www.nexusmods.com/deadspace2023/mods/163) 下载 1.2，将原包解压到 `Dead Space.exe` 所在目录并保留目录结构。若原版 DualSensitive 仍在，先卸载它，再安装或恢复 DeadSpaceFix 的文件。
2. 下载 [Windows 11 x64 ZIP](https://github.com/machanic/dead-space-2023-dualsense-dlss/releases/download/v1.0.1-native.1/dead-space-2023-dualsense-dlss-win11-x64.zip)，直接解压到同一个游戏目录。ZIP 会放入 `DeadSpaceFix/mods/dualsense-native.dll`。升级时覆盖同名 DLL。如果 `DeadSpaceFix/mods/` 里还有旧版 `dualsense-mod.dll`，将它移出该目录，避免重复加载。
3. 接上 USB DualSense，从 Steam 库启动游戏。在游戏内开启 DLSS，按 **F8** 打开 DeadSpaceFix 设置。

安装后的文件位置：

- 游戏根目录（与 `Dead Space.exe` 同级）：`dinput8.dll`、`nvngx_dlss.dll`、`nvngx_dlssg.dll`，均来自 DeadSpaceFix 1.2。
- `DeadSpaceFix/streamline/`：DeadSpaceFix 原包提供的七个 Streamline DLL。保留在该目录中。
- `DeadSpaceFix/mods/dualsense-native.dll`：由本项目的 Windows ZIP 提供。无需手动复制到游戏根目录。

若 F8 可用但扳机未生效，检查 `%LOCALAPPDATA%/DeadSpaceFix1/DeadSpaceFix.ini` 的 `[Mods]` 下是否设置了 `Load=0`，如有则改为 `Load=1` 后重启。手柄与 DLSS 日志也在该目录。卸载本项目时，只需退出游戏并移除 `DeadSpaceFix/mods/dualsense-native.dll`。



### 从源码编译

在安装了 Visual Studio C++ Build Tools、x64 工具链及 Windows SDK 的电脑上运行 `build.cmd`。脚本生成 `build/dualsense-native.dll`，并执行八种武器的效果报文、换枪、空弹、松开瞄准和蓄力切换测试。

## English

A Windows integration for **Dead Space (2023)** that combines DualSense adaptive triggers with DeadSpaceFix DLSS and frame generation. Launch from your Steam Library. No separate controller service, scheduled task, or launch script is required.

### Features

- **DualSense adaptive triggers.** Uses the original v1.0.1 weapon IDs and eight sets of L2/R2 profiles, including weapon changes, empty magazines, aim release, and Contact Beam charge transitions. The game's weapon state selects the profile. Physical HID readings drive trigger input.
- **DLSS and frame generation.** Provided by the separately distributed DeadSpaceFix 1.2. Enable DLSS in the game and press **F8** for its settings. Availability depends on your NVIDIA GPU, drivers, and game settings.
- **Test coverage.** Windows x64, Steam, and a wired USB DualSense. Bluetooth uses the upstream transport and has limited hands-on validation. Other storefront builds have not been fully tested.

### Why this integration exists

The original DualSensitive and DeadSpaceFix each install a different DLL named `dinput8.dll` next to `Dead Space.exe`. Whichever is installed last overwrites the other's loader. That can leave you with adaptive triggers and no F8 overlay, or working DLSS frame generation with no trigger feedback. This project uses the DeadSpaceFix loader to load a rebuilt DualSense plugin, so both features can run from a normal Steam Library launch.

### Install the prebuilt Windows 11 x64 release

1. Close the game. If **DeadSpaceFix 1.2** is installed, skip to step 2. For a fresh install, download 1.2 from [DeadSpaceFix #163](https://www.nexusmods.com/deadspace2023/mods/163) and extract it next to `Dead Space.exe`, preserving the folder layout. If the original DualSensitive is still installed, uninstall it before installing or restoring DeadSpaceFix.
2. Download the [Windows 11 x64 ZIP](https://github.com/machanic/dead-space-2023-dualsense-dlss/releases/download/v1.0.1-native.1/dead-space-2023-dualsense-dlss-win11-x64.zip) and extract it into the same game directory. It installs `DeadSpaceFix/mods/dualsense-native.dll`. Overwrite that DLL when updating. Move any older `dualsense-mod.dll` out of `DeadSpaceFix/mods/` to avoid loading both.
3. Connect your DualSense over USB and launch from Steam. Enable DLSS in the game, then press **F8** to open DeadSpaceFix settings.

Expected file locations:

- Alongside `Dead Space.exe`: `dinput8.dll`, `nvngx_dlss.dll`, and `nvngx_dlssg.dll`, all supplied by DeadSpaceFix 1.2.
- `DeadSpaceFix/streamline/`: the seven Streamline DLLs from DeadSpaceFix. Keep them in that folder.
- `DeadSpaceFix/mods/dualsense-native.dll`: supplied by this project's Windows ZIP. Extract the archive as laid out.

If F8 works but trigger effects are missing, check `%LOCALAPPDATA%/DeadSpaceFix1/DeadSpaceFix.ini`. If `[Mods]` contains `Load=0`, set it to `Load=1` and restart. Controller and DLSS logs are in the same folder. To uninstall this plugin, close the game and remove `DeadSpaceFix/mods/dualsense-native.dll`.



### Build from source

Install Visual Studio C++ Build Tools with the x64 toolchain and Windows SDK, then run `build.cmd`. It produces `build/dualsense-native.dll` and runs tests covering all eight weapon reports, weapon changes, empty magazines, aim release, and charged shots.

## Credits and licenses · 致谢与许可

Based on [Thanos Petsas's DualSensitive v1.0.1](https://github.com/tpetsas/dead-space-dualsense-mod/releases/tag/v1.0.1), commit `2e479dd6acd78cf7a7f13a3c88741de85080bfb3`. The repository includes the matching DualSensitive and MinHook source dependencies and their license notices. DeadSpaceFix remains a separate upstream download. This repository contains source code and build tests. Its Release also provides a prebuilt Windows plugin. Game files, NVIDIA binaries, proprietary DeadSpaceFix binaries, and installers are distributed separately by their respective owners.

本仓库保留 DualSensitive 和 MinHook 的上游许可。游戏文件、NVIDIA DLL 和 DeadSpaceFix 二进制由各自上游提供。
