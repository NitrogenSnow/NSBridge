# 鸿蒙生态桥接（NSBridge）

**非官方、社区维护的 HarmonyOS 游戏引擎 / 兼容桥 — 把旧 DirectX 8 RTS 游戏《命令与征服：绝命时刻》接入鸿蒙移动端的源码预览**

本仓库当前是 **source preview**：只提供源代码，不包含可安装的 HAP 或 APK，也没有上架任何应用商店。本项目是**修改版，不是原版程序**，与 Electronic Arts Inc.、Huawei Technologies Co., Ltd. 均无关联，未获其赞助、认可或授权。

> 本项目不包含 Command & Conquer: Generals 或 Command & Conquer: Generals – Zero Hour 的任何游戏数据，包括但不限于 `.big` 数据包、地图、美术、模型、音频、视频、界面、本地化文本、原版字体和原版标志。运行所需的游戏数据必须由你从合法取得的正版副本中自行提供。本项目不提供游戏文件下载，不托管或引导获取任何游戏资源。

源码预览标签：`v0.1.0-source-preview`  
仓库地址：<https://github.com/NitrogenSnow/NSBridge>

## 当前状态

- 当前开发验证以 HarmonyOS arm64-v8a 真机为主（开发环境）；x86_64 模拟器构建路径仍保留。
- 本项目当前只以 HarmonyOS 为支持目标；源码树保留的 Android/iOS 分支来自上游基座，不参与本项目的构建、验证或发布。
- OHOS 使用独立的触控适配，当前开发版包含可调节的 HUD 触控按钮（0-9、X、路线）、局内布局拖动、隐形摇杆、小地图点击/拖动和建造摆放取消按钮等；这些操作仍在迭代。Android/iOS 分支保留上游原有触控行为，不是本项目的支持目标。
- 不同屏幕比例、设备形态下的操作适配仍在进行；实机演示视频（B 站）：<https://www.bilibili.com/video/BV1YbUDzKE51/>，视频文件不随本仓库分发。
- 尚不包含应用内游戏数据导入界面或面向普通用户的导入流程。
- 没有公开的可安装 HAP，不承诺“无需正版数据即可运行”。
- 引擎/桥仍在开发中；本仓库是源码预览，不是完整的发行产品。

## 代码路线与归属

NSBridge 不是从零实现的引擎，而是在既有开源引擎和移动端移植工作上的继续开发：

1. **原始代码来源**：Electronic Arts 以 GPLv3 发布的 Command & Conquer Generals / Zero Hour 源代码（附 Electronic Arts additional terms）。
2. **社区基座**：TheSuperHackers/GeneralsGameCode、fbraz3/GeneralsX 等社区项目的修复和移植工作；本仓库直接使用 [MYSOREZ/GeneralsZH-Android-Port](https://github.com/MYSOREZ/GeneralsZH-Android-Port) 的 Zero Hour 工作树快照（基座 commit `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`）。基座中已有的 OHOS 适配也随工作树保留。
3. **NSBridge 的继续开发**：在上述基座上继续完善 HarmonyOS 适配与维护。本仓库中的 OHOS 应用接入、触控输入与 HUD 界面、arm64-v8a 真机验证、应用工程以及构建/发布文档等工作，同样按本仓库许可证提供；基座已有修改与后续修改的边界见 [docs/UPSTREAM.md](docs/UPSTREAM.md)。

当前 OHOS 构建的实际技术路径：HarmonyOS Stage 应用以 XComponent 提供 Surface，由 SDL3 提供 OHOS 平台层；渲染使用 `d3d8gles`（Direct3D 8 → GLES3）静态渲染器；音频使用 OpenAL Soft 的 SDL3/OHAudio 后端。DXVK 只使用其 native DirectX 头文件，当前 OHOS 构建不构建或链接 DXVK 库。构建范围和固定依赖版本见 [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md)。

更完整的技术路径、取舍、验证边界和可参考部分见 [docs/TECHNICAL-NOTES.md](docs/TECHNICAL-NOTES.md)。

**归属说明**：原始引擎及上游社区代码的版权、署名和许可证仍归 Electronic Arts 及各上游项目与贡献者所有；本仓库不主张对这些上游工作的所有权。当前仓库由 NitrogenSnow 作为继续开发者维护；维护者不是原版引擎或全部上游代码的技术拥有者，也不代表 Electronic Arts、Huawei 或任何上游项目。NSBridge 在本仓库中的修改同样按 GPLv3 + EA additional terms 提供，完整条款见 [LICENSE.md](LICENSE.md)。

**AI 生成说明**：本仓库 NSBridge 部分的程序员为 AI（人工智能）；NSBridge 的新增和修改代码、文档由 AI 构建/编写，人类维护者负责需求提出、审核、测试、构建、签名与发布决定。上游 Electronic Arts 及各社区项目的源码不属于本项目的 AI 生成内容，其版权、署名和许可证仍归各自权利人。

## 仓库内容

| 路径 | 内容 |
| --- | --- |
| `engine/` | 基于上游工作树的 OHOS 修改版引擎/桥源码（当前 Zero Hour 构建使用的工作树子集）。保留上游 `LICENSE.md` 和版权头。 |
| `ohos-app/` | HarmonyOS Stage 模型应用源码、资源与构建配置；不包含 `entry/libs` 预编译库。 |
| `scripts/` | 已移除本机路径的参考构建脚本，以及 GLM/GLI 的 CMake 配置。 |
| `tools/ohos-ffmpeg/` | FFmpeg 交叉构建使用的 DevEco/OpenHarmony 工具链包装器。 |
| `third_party/licenses/` | 未随仓库分发的第三方依赖的许可文本副本。 |
| `docs/` | 上游来源、构建说明、技术说明和发布合规声明。 |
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

NSBridge (桥接) is an unofficial, community-maintained, modified engine/bridge for HarmonyOS. This repository is a **source preview only**: no HAP/APK is included, no app-store release exists, and no Command & Conquer game data is distributed. You must supply your own legally obtained game data. The project is licensed under **GPLv3 with Electronic Arts' additional terms**; see [LICENSE.md](LICENSE.md). Third-party notices are in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md); build and provenance notes are in [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md) and [docs/UPSTREAM.md](docs/UPSTREAM.md). The engine directory is the Zero Hour OHOS working-tree snapshot, not a mirror of every path in the upstream Git index; see [docs/UPSTREAM.md](docs/UPSTREAM.md) for the exact scope. Development validation is currently on an arm64-v8a HarmonyOS tablet in a developer environment, while the x86_64 emulator build path is retained. The current target is HarmonyOS only; the Android and iOS branches are inherited upstream code and are not supported build targets. OHOS uses its own touch adaptations, including adjustable HUD buttons, in-game layout editing, a hidden joystick, map touch and a building-placement cancel button; these controls are still evolving, while other platforms keep their original touch behavior. Touch-control layout and camera operation adaptation for different screen aspect ratios and device form factors is in progress; the demo video is available on Bilibili: <https://www.bilibili.com/video/BV1YbUDzKE51/>; video files are not bundled with this repository. This is a modified version, not the original program, and it is not affiliated with or endorsed by Electronic Arts Inc. or Huawei Technologies Co., Ltd.

A Chinese-language technical note on the porting path, renderer/audio trade-offs, validation limits and reusable parts is in [docs/TECHNICAL-NOTES.md](docs/TECHNICAL-NOTES.md).

**Code lineage and attribution.** NSBridge is a continuation of existing work, not a from-scratch engine. It builds on Electronic Arts' GPLv3 Generals / Zero Hour source, community work from TheSuperHackers/GeneralsGameCode and fbraz3/GeneralsX, and the [MYSOREZ/GeneralsZH-Android-Port](https://github.com/MYSOREZ/GeneralsZH-Android-Port) Zero Hour working-tree snapshot (base commit `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`), including OHOS changes already present in that base. The repository is maintained by NitrogenSnow as a continuing developer; the maintainer is not the technical owner of the original engine or of all upstream code and does not represent Electronic Arts, Huawei or any upstream project. Upstream copyright, attribution and licences remain with their respective holders. NSBridge modifications are provided under GPLv3 with Electronic Arts' additional terms. On OHOS the renderer is the statically linked `d3d8gles` (Direct3D 8 to GLES3); DXVK is used only for native DirectX headers and is not built or linked.

**AI disclosure.** For the NSBridge-specific work, the programmer is an AI; NSBridge's newly added and modified code and documentation were generated by AI under the human maintainer's direction. The human maintainer is responsible for requirements, review, testing, builds, signing and release decisions. Upstream Electronic Arts and community project source is not AI-generated work of this project and retains its original copyright, attribution and licences.
