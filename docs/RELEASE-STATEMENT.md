# 桥接（NSBridge）— 合规与发布声明

本文件是项目的公开合规声明，不是法律意见；具体许可权利以 [LICENSE.md](../LICENSE.md) 为准。

## 中文

桥接（英文名 **NSBridge**，HarmonyOS 应用 ID：`com.nitrogensnow.nsbridge`）是一个非官方、由社区维护、当前以**源码预览**形式免费提供的 HarmonyOS 游戏引擎/兼容桥（下称“本项目”）。本项目是**修改版，不是原版程序**，与 Electronic Arts Inc.、Westwood Studios 及其关联公司没有任何关联，也未获其赞助、认可或授权。本项目同样与 Huawei Technologies Co., Ltd. 无关联或背书关系。

### 游戏资源不在发布内容内

本项目**不包含、也不分发** Command & Conquer: Generals 或 Command & Conquer: Generals – Zero Hour 的任何游戏资源，包括但不限于 `.big` 数据包、地图、美术、模型、音频、视频、界面、文本/本地化、原版字体、标志和其他 Electronic Arts 版权材料。

本源码仓库只包含引擎/桥源代码、HarmonyOS 应用源代码、构建脚本、开源字体（Source Han Sans SC，SIL OFL 1.1，许可证和声明随附）、少量上游引擎测试/回退资源（见 [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md)）、第三方许可文本和项目文档。构建/运行所需的开源库需要开发者从各自上游获取；仓库不随附预编译库。

本项目不提供游戏文件下载，不托管或引导获取第三方游戏资源。使用本项目运行游戏需要你拥有通过合法渠道取得的正版游戏副本，并自行提供相应游戏数据；通常需要同时具备 base Generals 与 Zero Hour 的正版数据。当前源码预览不包含应用内数据导入界面，也没有面向普通用户的导入教程；具体数据要求取决于实际运行内容。获取正版游戏请使用 EA App、Steam 等官方渠道。

### 许可证与源代码

引擎/桥基于 Electronic Arts 以 GNU GPL v3 发布的 Command & Conquer Generals / Zero Hour 源代码，并沿用了 GeneralsGameCode、GeneralsX、GeneralsZH-Android-Port 等社区项目的修改。完整许可证、Electronic Arts 附加条款及上游版权声明见 [LICENSE.md](../LICENSE.md) 和 [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md)。

本项目按 GPLv3 发布（包含 EA 附加条款）；分发本程序的二进制版本时，必须同时遵守 GPLv3 的对应源代码提供要求。对应版本的源代码可从 <https://github.com/NitrogenSnow/NSBridge> 的 `v0.1.0-source-preview` 标签获取。当前源码预览针对 Zero Hour OHOS 构建路径；任何未来的二进制/HAP 发布前都必须重新核对对应源码的完整性，并发布与该二进制对应的完整源码和标签。

本源码预览的引擎目录是 Zero Hour OHOS 工作树快照，工作树范围和未包含的上游路径见 [docs/UPSTREAM.md](UPSTREAM.md)；它不是上游仓库所有平台目标的完整镜像。

任何修改版都必须标明自己是修改版，不得冒充原版程序；版权声明和许可证条款不得移除。

GPLv3 和 EA 附加条款特别说明：EA 不授予任何商标权或公开权；修改版不得使用 Electronic Arts 的商标，不得声称与 EA 存在关联。Command & Conquer、Generals、Zero Hour 及相关名称和标志是 Electronic Arts 或其关联公司的商标；本声明提及这些名称仅用于说明本项目兼容的游戏，不表示任何授权、赞助或关联。HarmonyOS/鸿蒙是华为技术有限公司的商标；本项目不是华为官方产品，也未获华为认可或授权。

### 免费与捐助

本项目当前免费提供，不设付费墙、付费版本或付费功能。若以后提供捐助链接，捐助仅用于支持开发与维护，不购买游戏资源、游戏授权或任何额外内容，也不以捐助换取游戏数据、规避许可证或限制 GPL 授予的权利。所有公开构建仍遵守 GPLv3；捐助不改变许可证授予的权利。

### 分发渠道

当前没有可安装的 HAP，也没有任何应用商店发布。本仓库通过 <https://github.com/NitrogenSnow/NSBridge> 提供源代码；源码预览标签/Release 仅包含源代码，不包含 HAP、APK、原生二进制包或游戏数据。本项目不是 Electronic Arts 官方产品，也没有获得其认可或授权；如将来考虑发布 HAP 或上架应用市场，将另行进行许可证、商标和商店政策审查。

### 免责声明

本项目按“现状”提供，不附带任何明示或暗示的担保。GPLv3 与 EA 附加条款中的免责与责任限制条款适用。本项目是社区版本，不保证兼容性、可用性或无错误；处理数据前请自行备份你的游戏存档和文件。

## English notice

NSBridge (桥接) is an **unofficial, community-made, free-of-charge modified engine/bridge** for HarmonyOS, currently distributed as a **source preview**. It is **not affiliated with, endorsed by, or sponsored by Electronic Arts Inc.** or Huawei Technologies Co., Ltd.

**No Command & Conquer: Generals / Zero Hour game assets are included or distributed** — no `.big` archives, maps, artwork, models, audio, video, interface files, localisation text, original fonts or logos. This source repository contains the engine/bridge source, HarmonyOS app source, build scripts, the open-source Source Han Sans font under SIL OFL 1.1, a small set of upstream engine fallback/test assets (listed in [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md)), third-party licence texts, and project documentation. You must supply your own legally obtained copy of the game and provide/import its data yourself; this preview includes no in-app data-import UI or end-user import guide.

The engine/bridge is licensed under **GPLv3 with Electronic Arts' additional terms**; the corresponding source is available from <https://github.com/NitrogenSnow/NSBridge> at tag `v0.1.0-source-preview`. Distributing binaries without the corresponding source required by GPLv3 is not permitted. This source preview covers the Zero Hour OHOS build path; any future binary/HAP release must re-check source completeness and publish the complete corresponding source and tag for that binary. This is a modified version, not the original program. Command & Conquer, Generals, Zero Hour and related marks are trademarks of Electronic Arts Inc.; they are named here only to identify the game this project is compatible with. HarmonyOS is a trademark of Huawei Technologies Co., Ltd.; this project is not an official Huawei product and is not endorsed by or affiliated with Huawei.

The engine directory is a Zero Hour OHOS working-tree snapshot, not a mirror of every upstream platform target; see [docs/UPSTREAM.md](UPSTREAM.md) for the working-tree scope and paths that were not reconstructed.

No installable HAP and no app-store release exists at this time. Source-only tags/Releases are available at <https://github.com/NitrogenSnow/NSBridge> and do not contain HAPs, APKs, native binary packages or game data. The software is provided "as is", without warranty of any kind; see the full licence for details.
