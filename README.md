# 鸿蒙生态桥接（NSBridge）

**非官方、社区维护的 HarmonyOS 游戏引擎 / 兼容桥 — 源码预览**

本仓库当前是 **source preview**：只提供源代码，不包含可安装的 HAP 或 APK，也没有上架任何应用商店。本项目是**修改版，不是原版程序**，与 Electronic Arts Inc.、Huawei Technologies Co., Ltd. 均无关联，未获其赞助、认可或授权。

> 本项目不包含 Command & Conquer: Generals 或 Command & Conquer: Generals – Zero Hour 的任何游戏数据，包括但不限于 `.big` 数据包、地图、美术、模型、音频、视频、界面、本地化文本、原版字体和原版标志。运行所需的游戏数据必须由你从合法取得的正版副本中自行提供。本项目不提供游戏文件下载，不托管或引导获取任何游戏资源。

源码预览标签：`v0.1.0-source-preview`  
仓库地址：<https://github.com/NitrogenSnow/NSBridge>

## 当前状态

- 当前开发验证以 HarmonyOS arm64-v8a 真机为主（开发环境）；x86_64 模拟器构建路径仍保留。
- 本项目当前只以 HarmonyOS 为支持目标；源码树保留的 Android/iOS 分支来自上游基座，不参与本项目的构建、验证或发布。
- OHOS 使用独立的触控适配，当前开发版包含可调节的 HUD 触控按钮（0-9、X、路线）、局内布局拖动、隐形摇杆、小地图点击/拖动和建造摆放取消按钮等；这些操作仍在迭代。Android/iOS 分支保留上游原有触控行为，不是本项目的支持目标。
- 不同屏幕比例、设备形态下的操作适配仍在进行；实机演示视频后续单独发布，不随本仓库分发。
- 尚不包含应用内游戏数据导入界面或面向普通用户的导入流程。
- 没有公开的可安装 HAP，不承诺“无需正版数据即可运行”。
- 引擎/桥仍在开发中；本仓库是源码预览，不是完整的发行产品。

## 仓库内容

| 路径 | 内容 |
| --- | --- |
| `engine/` | 基于上游工作树的 OHOS 修改版引擎/桥源码（当前 Zero Hour 构建使用的工作树子集）。保留上游 `LICENSE.md` 和版权头。 |
| `ohos-app/` | HarmonyOS Stage 模型应用源码、资源与构建配置；不包含 `entry/libs` 预编译库。 |
| `scripts/` | 已移除本机路径的参考构建脚本，以及 GLM/GLI 的 CMake 配置。 |
| `tools/ohos-ffmpeg/` | FFmpeg 交叉构建使用的 DevEco/OpenHarmony 工具链包装器。 |
| `third_party/licenses/` | 未随仓库分发的第三方依赖的许可文本副本。 |
| `docs/` | 上游来源、构建说明和发布合规声明。 |
| `LICENSE.md` | 完整的 GPLv3 + Electronic Arts additional terms。 |
| `THIRD-PARTY-NOTICES.md` | 第三方组件、资产例外和许可证说明。 |

## 构建

本仓库目前不是一键可构建的发行版。引擎构建需要未修改的第三方源码、DevEco Studio 和 OpenHarmony 工具链；HAP 签名材料和签名配置**不在这份源码预览中**。参考步骤和依赖版本见 [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md)，脚本说明见 [scripts/README.md](scripts/README.md)。

- 脚本不会下载依赖或游戏数据；它们使用你自己准备好的依赖工作区。
- HAP 构建应使用 DevEco Studio 和你自己的签名配置。
- 仓库中的参考构建脚本仍以 x86_64 为主；开发环境已进行 arm64-v8a 真机验证，但完整的 arm64 依赖构建链未随本仓库提供，也未从全新 clone 完整重建。

## 许可证与来源

- 主许可证：[LICENSE.md](LICENSE.md)，即 **GPLv3 + Electronic Arts additional terms** 完整原文。任何分发都必须保留许可证和版权声明；本项目是修改版。
- 第三方声明：[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md)；许可文本副本见 [third_party/licenses/README.md](third_party/licenses/README.md)。
- 发布合规声明：[docs/RELEASE-STATEMENT.md](docs/RELEASE-STATEMENT.md)。
- 上游来源与修改记录：[docs/UPSTREAM.md](docs/UPSTREAM.md)。
- 基座：[`MYSOREZ/GeneralsZH-Android-Port`](https://github.com/MYSOREZ/GeneralsZH-Android-Port)，commit `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`。
- 社区 lineage：[`TheSuperHackers/GeneralsGameCode`](https://github.com/TheSuperHackers/GeneralsGameCode)、[`fbraz3/GeneralsX`](https://github.com/fbraz3/GeneralsX) 等。
- 本仓库从干净工作树创建全新的 Git 历史，不保留上游 `.git`；上游来源、修改说明和排除清单见 [docs/UPSTREAM.md](docs/UPSTREAM.md)。

源码树保留了少量上游引擎自带的回退/测试资源（位于 `engine/`，来自基座 commit 的 GPL 源码树）。它们不是从游戏数据包中提取的资源，详情见 [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md)。

## 已知限制

- 仓库内公开的参考构建脚本仍以 x86_64 为主；arm64-v8a 真机验证在开发环境完成，完整 arm64 依赖链未随仓库提供。应用内数据导入、正式签名和公开 HAP 尚未完成。
- 没有可安装 HAP、应用商店版本或终端用户安装说明。
- 应用工程当前没有应用内 About/许可展示页面；本仓库根目录与第三方声明提供源码预览的许可证信息，未来 HAP 的包内许可展示将另行处理。
- 参考脚本不包含完整的依赖引导方案；FreeType 等依赖需要按 [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md) 自行准备。
- 仓库准备过程中没有从全新 clone 重新执行完整构建；干净环境可复现性仍是已知限制。
- `engine/` 不是上游仓库所有路径的完整镜像：基座工作树中本身就不存在的 base Generals 代码、桌面工具/文档、上游打包/测试产物和 `GeneralsOnlineRelease` 等没有被重建。当前发布针对 Zero Hour OHOS 构建，详细边界见 [docs/UPSTREAM.md](docs/UPSTREAM.md)。

## English

NSBridge (桥接) is an unofficial, community-maintained, modified engine/bridge for HarmonyOS. This repository is a **source preview only**: no HAP/APK is included, no app-store release exists, and no Command & Conquer game data is distributed. You must supply your own legally obtained game data. The project is licensed under **GPLv3 with Electronic Arts' additional terms**; see [LICENSE.md](LICENSE.md). Third-party notices are in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md); build and provenance notes are in [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md) and [docs/UPSTREAM.md](docs/UPSTREAM.md). The engine directory is the Zero Hour OHOS working-tree snapshot, not a mirror of every path in the upstream Git index; see [docs/UPSTREAM.md](docs/UPSTREAM.md) for the exact scope. Development validation is currently on an arm64-v8a HarmonyOS tablet in a developer environment, while the x86_64 emulator build path is retained. The current target is HarmonyOS only; the Android and iOS branches are inherited upstream code and are not supported build targets. OHOS uses its own touch adaptations, including adjustable HUD buttons, in-game layout editing, a hidden joystick, map touch and a building-placement cancel button; these controls are still evolving, while other platforms keep their original touch behavior. Touch-control layout and camera operation adaptation for different screen aspect ratios and device form factors is in progress; demo videos will be published separately and are not bundled with this repository. This is a modified version, not the original program, and it is not affiliated with or endorsed by Electronic Arts Inc. or Huawei Technologies Co., Ltd.
