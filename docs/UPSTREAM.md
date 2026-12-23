# 上游来源、修改与保留项

## 基座与社区 lineage

- 本仓库的引擎源码取自 `MYSOREZ/GeneralsZH-Android-Port` 工作树，基座历史 commit 为 `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`。
- 该基座建立在 Electronic Arts 以 GPLv3 发布的 Command & Conquer Generals / Zero Hour 源代码之上，并包含 `TheSuperHackers/GeneralsGameCode`、`fbraz3/GeneralsX` 等社区项目的修改以及其他上游贡献。
- 本仓库从干净工作树创建全新的 Git 历史，不保留基座的 `.git`；上游历史、版权和来源通过本文件及源码中的版权头保留。
- 基座中已有的 OHOS 适配修改随工作树中实际存在的源码整体保留；本次发布准备没有重新整理或挑选这些历史修改。工作树本身是上游仓库的子集，边界见下节。
- 当前维护与继续开发：仓库由 NitrogenSnow 作为继续开发者维护；NSBridge 是在上述基座上的继续开发，不主张对上游引擎或全部社区代码的技术所有权。上游版权、署名与许可证保持不变。
- AI 生成说明：NSBridge 部分的新增和修改代码、文档由 AI 编写（程序员为 AI）；人类维护者负责需求、审核、测试、构建、签名和发布。上游代码不属于本项目的 AI 生成内容。详见 [README.md](../README.md) 与 [RELEASE-STATEMENT.md](RELEASE-STATEMENT.md)。

## 工作树快照的范围

基座仓库的 Git 索引有 6,472 个跟踪文件，但用于开发 OHOS Zero Hour 构建的工作树中只有其中 2,663 个跟踪文件。工作树中另有 1 个未跟踪的 OHOS 专用源码文件 `GeneralsMD/Code/GameEngine/Include/Common/GXStdFormat.h`（用于让 OHOS libc++ 构建选择 fmt::format），本次也随源码保留。其余 3,809 个索引中的路径没有出现在工作树中，本次没有从上游补回。

工作树中缺失的路径分布如下（均不在本次重建范围内）：

| 类别 | 缺失路径数 |
| --- | ---: |
| `Generals/`（base Generals 源码和工具；当前参考构建只构建 Zero Hour） | 1,183 |
| `Core/`（其中 875 个为 `Core/Tools/` 开发工具，2 个为预编译 ANGLE `.so`） | 877 |
| `GeneralsOnlineRelease/` | 694 |
| `tools/` | 473 |
| `GeneralsMD/Code/Tools/` | 320 |
| `docs/` | 186 |
| `languages/`、`apk/`、`flatpak/`、`ios/`、`references/`、部分 `assets/`、`GeneralsReplays/` | 76 |

缺失的 2,073 个代码文件（1,040 个 `.h`、1,030 个 `.cpp`、2 个 `.py`、1 个 `.c`）位于 base Generals 和桌面开发工具目录，不属于当前 Zero Hour OHOS 引擎库的源码路径。两个预编译 ANGLE `.so` 属于本就不应发布的二进制。

因此，本仓库是**当前 Zero Hour OHOS 构建所使用的工作树快照**，不是上游所有路径的完整镜像；这也是源码预览的已知边界。若以后要发布支持 base Generals 或其他平台构建的二进制，需要重新准备对应的完整源码。

## 发布准备中进行的修改（2026-12-22）

以下是 NSBridge 在发布准备阶段相对工作树快照所做的修改；该阶段没有为发布改变游戏操作或引擎行为。后续操作适配更新另见下一节。

### 应用可见身份

- `ohos-app/AppScope/app.json5`：bundleName 改为 `com.nitrogensnow.nsbridge`；versionCode 设为 `1000000`，versionName 设为 `0.1.0-source-preview`。
- `ohos-app/AppScope/resources/base/element/string.json` 与 `ohos-app/entry/src/main/resources/base/element/string.json`：应用名与 EntryAbility 标签改为“桥接”，描述改为不含开发构建标记的“桥接（NSBridge）— HarmonyOS 游戏引擎/兼容桥（源码预览）”。
- `ohos-app/AppScope/resources/base/media/` 与 `ohos-app/entry/src/main/resources/base/media/`：应用图标和启动图标替换为原创的 NSBridge 桥形几何标志。
- `ohos-app/oh-package.json5`、`ohos-app/entry/oh-package.json5`：改为项目描述和作者。全部许可证仍以仓库根目录的 `LICENSE.md` 与第三方声明为准。
- `ohos-app/.gitignore`：增加签名目录、原生库目录和 HAP 忽略规则。
- 未提交任何签名配置、证书或签名材料。

### 引擎产品可见文字

以下上游主菜单/水印字符串已改为中性的 NSBridge 标识，同时在仓库文档中保留完整上游归属：

- `engine/GeneralsMD/Code/GameEngineDevice/Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DMainMenu.cpp`
- `engine/GeneralsMD/Code/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/MainMenu.cpp`

新文字为 `NSBridge - based on GeneralsX`（Android 条件分支为 `NSBridge for Android - based on GeneralsX`）。其他 `GeneralsX` 字样仍作为代码注释、内部名称或文件系统兼容路径存在，不构成产品名称。

### 构建脚本与仓库文件

- 新增 `scripts/` 下的参考构建脚本和 GLM/GLI CMake 配置，移除原先硬编码的本机路径并改为参数/环境变量。
- 新增 `tools/ohos-ffmpeg/` 下的 FFmpeg 工具链包装器，改为通过 `DEVECO_HOME` 解析 DevEco Studio 工具链。
- 新增仓库根目录的 `.gitignore`、`.gitattributes`、`README.md`、`LICENSE.md`、`THIRD-PARTY-NOTICES.md`，以及 `docs/` 与 `third_party/licenses/`。
- 新增 `engine/README.md` 和 `ohos-app/README.md` 作为仓库入口说明。基座原先的 Android 项目根 README 没有带入本仓库。

## 操作适配更新（2026-12-22/23）

2026-12-22/23 的操作适配迭代已从开发工作区同步到本源码快照，用于开发环境的 arm64-v8a 真机测试；这不表示已经发布可安装 HAP。

- 新增 `engine/Core/GameEngine/Include/GameClient/TouchHudLayout.h`：保存 0-9、X、路线共 12 个 HUD 触控按钮的偏移，Options.ini 使用 `GXHudLayout`。
- 新增 `TouchHudButtons.h` 和 `TouchPlacementCancel.h`：共享 HUD 触控按钮几何和建造摆放取消按钮几何。
- 修改 `engine/Core/GameEngineDevice/Source/SDL3GameEngine.cpp`、`engine/Core/Main/SDL3Main.cpp`、`engine/GeneralsMD/Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DInGameUI.cpp`、`OptionsMenu.cpp`：OHOS 触控输入、HUD 按钮绘制、布局编辑和选项开关等。
- 修改 `engine/Core/GameEngine/Source/Common/System/UnicodeString.cpp` 和 `W3DControlBar.cpp`：区域设置下的宽字符格式化和控制栏相关修复。
- 修改 `engine/cmake/openal.cmake`，新增 `engine/cmake/ohos-sdl3/SDL3Config.cmake`：OpenAL Soft 的 SDL3 音频后端配置。
- 本轮更新不包含 HAP、预编译库、游戏数据、签名或演示视频；部分操作项仍在迭代。

## 发布前排除的内容

以下内容存在于开发工作树或基座中，但未包含在本次源码预览里：

### 游戏资源和游戏相关二进制

- 上游 Zero Hour 游戏界面文件，例如基座 `GeneralsZH/Data/Window/Menus/ExtrasMenu.wnd`。
- 基座 `android/` 下的 Android 应用工程及其游戏 UI 资源、启动图标资源和调试签名存储。该目录不是 OHOS 应用源码的一部分。
- 基座 `GeneralsMD/Code/Main/Generals.ico`（原版游戏图标）。
- 预编译的 `GeneralsMD/Run/BrowserEngine.dll`。
- 当前开发工作区中的应用 `entry/libs/`、构建输出、`.sign` 目录和任何 HAP/APK 文件。
- 任何 `.big` 数据包、地图、`.csf`、音频、视频或本地化游戏数据。

### 开发辅助文件和内部记录

- 所有嵌套 `.git` 目录、`GeneralsZH-Android-Port/.gitmodules`（其引用的 submodule 内容没有随本轮源码提供）。
- `GeneralsZH-Android-Port/scripts/get-assets.sh`：使用 Steam 命令行获取游戏资源的开发者脚本。
- 基座根目录的 Android 专用 README、`AGENTS.md`、`CONTRIBUTING.md`、`SECURITY.md`、`TESTING.md`，以及 `.github/`、`.devin/`、`.vscode/` 开发/辅助配置。
- 补丁残留文件 `W3DShaderManager.cpp.bak2`、`GameText.cpp.orig`、`GameText.cpp.rej`。
- 内部 notes、HANDOFF 文件、备份信息、设备序列号、本机路径、测试报告和日志。

## 保留的上游引擎测试/回退资源

`engine/Core/Libraries/Source/WWVegas/WW3D2/RequiredAssets/` 下保留了七个上游源码树中的文件：

- `AddProjectorGradient.tga`（1,068 字节）
- `Dazzle.INI`（6,406 字节；上游 DAZZLE 示例配置）
- `MultProjectorGradient.tga`（1,068 字节）
- `ShatterAVel.tbl`（209 字节）
- `w3d_missing_texture.tga`（49,196 字节）
- `ShatterPlanes0.w3d`（2,444 字节）
- `ShatterVel.tbl`（209 字节）

这些文件在基座 commit 中已被跟踪，属于引擎源码的回退/测试资源，来源是上游 GPL 源码树而不是游戏数据安装目录。保留它们是为了让引擎源码完整；它们按引擎的 GPLv3 + EA 附加条款提供。完整清单和说明见 [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md)。

除这些 RequiredAssets 文件外，仓库中的图片/模型类二进制资产只有 NSBridge 原创的应用图标和启动图标。应用字体是开源字体，许可见第三方声明。另有两个上游 `.ini` 文件：`Patches/SagePatch/resources/Override.ini` 是项目自身的设置覆盖配置，`cmake/meson-arm64-native.ini` 是 macOS 构建工具链文件；它们不是游戏数据。

## 未随仓库分发的依赖

SDL3、SDL_image、curl、FFmpeg、OpenAL Soft、FreeType、GLM、GLI、GameSpy SDK、LZHL 和 DXVK native headers 都是未修改的第三方源码/构建依赖，不在本仓库中分发。固定版本、获取方式和参考构建结构见 [docs/BUILD-OHOS.md](BUILD-OHOS.md)。参考构建中没有发现这些依赖检出树的未提交修改。

## 许可证

- 仓库根目录的 [LICENSE.md](../LICENSE.md) 是基座完整 GPLv3 + Electronic Arts additional terms 原文的逐字副本。
- `engine/LICENSE.md` 也保留了同一份许可证。
- 本仓库是修改版；任何副本都必须保留许可证、版权声明和“修改版”说明，不得冒充原版程序。
- 本项目与 Electronic Arts Inc. 无关联，与 Huawei Technologies Co., Ltd. 也无关联或背书关系；相关商标仅用于说明兼容对象或技术平台。
