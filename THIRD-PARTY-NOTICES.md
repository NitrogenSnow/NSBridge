# 第三方组件与资产声明（THIRD-PARTY-NOTICES）

本文件是 NSBridge 源码预览的工程合规说明，不是法律意见。主许可证（引擎/桥代码及本仓库的修改）是 [LICENSE.md](LICENSE.md) 中的 **GPLv3 + Electronic Arts additional terms**。下列第三方组件保留各自的许可证；当某个文件或目录另有声明时，以该声明为准。

本仓库**不随附或分发任何游戏数据**，也不提供游戏文件下载。源码树中保留的少量上游引擎回退/测试资源见下文“上游引擎测试/回退资源”一节。

## 1. 引擎与社区来源

- 引擎/桥基于 Electronic Arts 以 GNU GPL v3 发布的 Command & Conquer Generals / Zero Hour 源代码，并包含 Electronic Arts 的附加条款。
- 基座：`MYSOREZ/GeneralsZH-Android-Port`，commit `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`。
- 社区 lineage：`TheSuperHackers/GeneralsGameCode`、`fbraz3/GeneralsX` 及基座项目中的其他上游贡献。
- 这是修改版，不是原版程序。修改记录和排除清单见 [docs/UPSTREAM.md](docs/UPSTREAM.md)。
- 维护与继续开发：当前 NSBridge 仓库由 NitrogenSnow 作为继续开发者维护。NSBridge 是在上述基座上的继续开发，不主张对上游引擎或全部社区代码的技术所有权；上游版权、署名和许可证保持不变。
- AI 生成说明：本仓库 NSBridge 部分的程序员为 AI（人工智能）；NSBridge 新增和修改的代码、文档由 AI 编写，人类维护者负责需求、审核、测试、构建、签名与发布。上游代码不属于本项目的 AI 生成内容。详见 [README.md](README.md) 与 [docs/RELEASE-STATEMENT.md](docs/RELEASE-STATEMENT.md)。
- 引擎源码中可能还有各自带有版权头的其他第三方代码；这些文件按其自身声明处理。

## 2. 构建/运行依赖（不以源码形式随本仓库分发）

以下依赖的源码树未纳入本仓库。它们由开发者按 [docs/BUILD-OHOS.md](docs/BUILD-OHOS.md) 中记录的固定版本和获取方式准备。当前参考构建中使用的许可文本副本位于 [third_party/licenses/](third_party/licenses/README.md)。

| 组件 | 固定版本 / revision | 许可证 | 当前参考构建中的用途 | 许可文本 |
| --- | --- | --- | --- | --- |
| SDL3 | 3.5.3，commit `27e6319091db1b4f88dd4e9600e57fd64830076d` | zlib license | 应用/引擎的窗口、输入、平台层；共享库 `libSDL3.so` | [SDL3.LICENSE.txt](third_party/licenses/SDL3.LICENSE.txt) |
| SDL_image | 3.4.0，commit `ad58ecfc27a1bd09e510ceff8bbbdb1094806476` | zlib license | 图像加载；共享库 `libSDL3_image.so` | [SDL3_image.LICENSE.txt](third_party/licenses/SDL3_image.LICENSE.txt) |
| curl | 8.13.0，commit `1c3149881769e7bd79b072e48374e4c2b3678b2f` | curl license | 以静态库方式构建（`BUILD_SHARED_LIBS=OFF`）；关闭 SSL、SSH、HTTP/2 等特性 | [curl.COPYING](third_party/licenses/curl.COPYING) |
| FFmpeg | 8.1.2 | LGPL-2.1-or-later；参考 configure 未启用 `--enable-gpl` | 静态库；参考构建关闭程序、文档、网络、编码器、封装器、硬件加速，仅启用 file 协议 | [FFmpeg.LICENSE.md](third_party/licenses/FFmpeg.LICENSE.md)、[FFmpeg.COPYING.LGPLv2.1](third_party/licenses/FFmpeg.COPYING.LGPLv2.1) |
| OpenAL Soft | 1.24.2 | LGPL（本次使用的 `COPYING` 为 GNU Library GPL v2），另含 fmt（MIT）和 pffft 的独立许可 | 引擎音频后端（由引擎构建配置启用） | [OpenAL-Soft.COPYING](third_party/licenses/OpenAL-Soft.COPYING)、[fmt](third_party/licenses/OpenAL-Soft.fmt.LICENSE)、[pffft](third_party/licenses/OpenAL-Soft.pffft.LICENSE) |
| FreeType | OpenHarmony 镜像 commit `56d72944eeb873789ff3fd7a1e24cec5dac09649`（tag `OpenHarmony-v6.0-Release`） | FreeType License (FTL) 或 GPLv2-or-later 双许可 | 字体渲染；开发者需将兼容的静态构建安装到 `ohos-deps/<abi>` | [FreeType.LICENSE.TXT](third_party/licenses/FreeType.LICENSE.TXT)、[FTL](third_party/licenses/FreeType.FTL.TXT)、[GPLv2](third_party/licenses/FreeType.GPLv2.TXT) |
| GLM | 1.0.1，commit `0af55ccecd98d4e5a8d1fad7de25ba429d60e863` | Happy Bunny License 或 MIT License 双许可 | 数学库，header-only | [GLM.copying.txt](third_party/licenses/GLM.copying.txt) |
| GLI | `gli-g-truc` header-only 树（参考配置记录的 g-truc/gli commit 为 `779b99ac6656e4d30c3b24e96e0136a59649a869`） | Apache License 2.0 | 图像/纹理处理，header-only | [GLI.LICENSE.txt](third_party/licenses/GLI.LICENSE.txt) |
| DXVK native headers | fbraz3/dxvk commit `46a3bc018bcae408d49d3c500e4e536a11f6789a` | zlib/libpng license | OHOS 编译所需的 DirectX 8 头文件（header-only，不构建/不链接 DXVK 库） | [DXVK.LICENSE.txt](third_party/licenses/DXVK.LICENSE.txt) |
| GameSpy SDK | commit `07e3d15c500415abc281efb74322ab6d9c857eb8` | BSD 3-Clause | 网络浏览/房间相关代码；共享库 `libgamespy.so` | [GameSpySDK.LICENSE](third_party/licenses/GameSpySDK.LICENSE) |
| LZH-Light (LZHL) | 1.0，commit `dfd96e2ca64adaddb35dd4ebadd6add7d5586783` | 自定义宽松许可（见许可文本） | 压缩/解压代码，由引擎构建启用 | [LZHL.LICENSE.txt](third_party/licenses/LZHL.LICENSE.txt) |
| zlib | 1.3.1（HarmonyOS NDK 中提供的版本） | zlib license | curl 构建启用 `CURL_ZLIB=ON`；也可能被其他依赖传递使用 | [zlib.LICENSE.txt](third_party/licenses/zlib.LICENSE.txt) |
| libc++ | HarmonyOS native SDK 提供的 `libc++_shared.so` | Apache License 2.0 with LLVM Exceptions | 应用打包的 C++ 运行时共享库 | [LLVM.NOTICE.txt](third_party/licenses/LLVM.NOTICE.txt)、[libc++ 说明](third_party/licenses/libc++.NOTICE.txt) |

补充说明：

- SDL_image 的某些可选图像后端以及 SDL3 的某些平台模块有自己的许可；具体取决于依赖构建配置。未来发布二进制时，应以实际构建的依赖许可证清单重新核对。
- 当前源码预览**不发布 HAP、APK 或任何二进制安装包**，因此这里列出的二进制分发义务尚未被触发。任何未来的二进制发布都需要重新核对 GPLv3 的对应源码提供义务、LGPL 组件的重链接/源码提供要求，以及应用内的通知/许可展示。
- DXVK 库本身不参与当前 OHOS 构建（参考 configure 使用 `SAGE_USE_DX8=OFF`），但 OHOS 的 d3d8gles/CompatLib 编译需要 DXVK 的 native DirectX 头文件；其许可证文本见 `third_party/licenses/DXVK.LICENSE.txt`。

## 3. 字体

- 应用使用的字体文件是 `ohos-app/entry/src/main/resources/rawfile/fonts/arial.ttf`，内容为 **Source Han Sans SC Regular**。文件名保留为 `arial.ttf`，用于匹配引擎的字体查找逻辑。
- 字体按 **SIL Open Font License 1.1** 分发。OFL 文本和字体声明随应用源码提供：
  - `ohos-app/entry/src/main/resources/rawfile/fonts/SourceHanSans-OFL.txt`
  - `ohos-app/entry/src/main/resources/rawfile/fonts/FONT-NOTICE.txt`
  - 中央副本：[SourceHanSans-OFL.txt](third_party/licenses/SourceHanSans-OFL.txt)、[SourceHanSans-FONT-NOTICE.txt](third_party/licenses/SourceHanSans-FONT-NOTICE.txt)

## 4. 上游引擎测试/回退资源

以下七个文件位于 `engine/Core/Libraries/Source/WWVegas/WW3D2/RequiredAssets/`，在上游基座 commit 中已被跟踪。它们属于上游引擎源码树中的回退/测试资源，不是从用户游戏数据中取得的文件；保留它们是为了让引擎源码保持完整。它们随引擎源码按同一 GPLv3 + EA 附加条款提供。

| 文件 | 大小（字节） |
| --- | ---: |
| `AddProjectorGradient.tga` | 1,068 |
| `Dazzle.INI` | 6,406 |
| `MultProjectorGradient.tga` | 1,068 |
| `ShatterAVel.tbl` | 209 |
| `w3d_missing_texture.tga` | 49,196 |
| `ShatterPlanes0.w3d` | 2,444 |
| `ShatterVel.tbl` | 209 |

`Dazzle.INI` 是上游引擎的 DAZZLE 示例配置（文件头标注为 sample/reference-only），两个 `.tbl` 是上游引擎测试数据表。它们与上述四个图像/模型文件一样，来源是基座源码树，不是从游戏安装中提取的数据。

这是本仓库里仅有的上游图片/模型类二进制文件。其余图片是 NSBridge 的原创应用图标；字体是上面列出的开源字体。仓库不包含原版游戏图标、游戏 UI 的 `.wnd` 文件、`.big` 数据包、地图、音频或其他游戏资源。

其他可能被机械审计脚本标记为 `.ini` 的文件不是游戏数据：`engine/Patches/SagePatch/resources/Override.ini` 是项目对少量镜头/滚动设置值的覆盖配置，`engine/cmake/meson-arm64-native.ini` 是 macOS 构建工具链文件。

## 5. 本项目的原创资产

`ohos-app` 中的应用图标和启动图标是为 NSBridge 绘制的原创几何桥形标志，未使用 Electronic Arts 或原版游戏美术。它们作为本仓库的一部分，按仓库主许可证（GPLv3 + EA 附加条款）提供。

## 6. 许可文本位置

- 完整主许可证和 EA 附加条款：[LICENSE.md](LICENSE.md)（仓库根目录也有上游引擎副本 `engine/LICENSE.md`）。
- 第三方许可文本副本：[third_party/licenses/](third_party/licenses/README.md)。
- 上游来源、修改和排除清单：[docs/UPSTREAM.md](docs/UPSTREAM.md)。
- 构建环境和依赖固定版本：[docs/BUILD-OHOS.md](docs/BUILD-OHOS.md)。
