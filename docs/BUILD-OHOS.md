# HarmonyOS 构建说明（参考）

本页描述 NSBridge 源码预览的参考构建环境、依赖版本和脚本用法。它不是一键安装指南；当前仓库也不包含可安装 HAP、预编译库或签名材料。

> 状态说明：本仓库的构建脚本来自开发工作区并移除了本机路径。仓库准备期间没有从全新 clone 重新执行完整构建，因此“干净环境完全可复现”仍是已知限制。开发环境已验证 x86_64 构建和 arm64-v8a 真机运行；公开仓库中的参考脚本仍以 x86_64 为主，完整的 arm64 依赖链未随仓库提供。

## 1. 参考环境

- Windows 上的 DevEco Studio 26.0.1.450，OpenHarmony/HarmonyOS native SDK；应用的 targetSdkVersion/compatibleSdkVersion 为 `5.0.4(16)`。
- PowerShell 7（`pwsh`）运行 `scripts/*.ps1`。
- MSYS2 用于 FFmpeg 交叉构建（`tools/ohos-ffmpeg` 中的包装器）。
- 当前参考配置的目标是 `z_generals`（Zero Hour），使用 x86_64；配置不构建 DXVK 库、关闭 DX8，但 OHOS 的 d3d8gles/CompatLib 编译仍需要 DXVK 的 native DirectX 头文件；启用 SDL3、OpenAL Soft、GLM、FFmpeg 和静态 curl。
- 本仓库公开的参考依赖脚本以 x86_64 为主；开发环境中的 arm64-v8a 真机验证使用额外的 arm64 依赖构建，本仓库未包含这些脚本。
- 不使用 vcpkg。

## 2. 工作区布局

仓库本身不包含未修改的第三方源码。参考脚本按下面的布局查找依赖（仓库可以放在工作区的 `NSBridge/` 子目录中）：

```text
<workspace>/
  NSBridge/                         # 本仓库
  SDL3/                             # SDL 3.5.3，commit 27e6319...
  SDL_image/                        # SDL_image 3.4.0，commit ad58ecf...
  curl-8.13.0/                      # curl 8.13.0，commit 1c31498...
  freetype/                         # OpenHarmony FreeType 镜像，commit 56d7294...
  glm/                              # GLM 1.0.1，commit 0af55cc...
  gli-g-truc/                       # g-truc/gli header tree（见下）
  dxvk-headers/                     # DXVK native DirectX headers（只使用头文件）
  ffmpeg-8.1.2/                     # FFmpeg 8.1.2
  openal-soft-1.24.2/               # OpenAL Soft 1.24.2
  deps/
    gamespy-src/                    # GameSpy SDK，commit 07e3d15...
    lzhl-src/CompLibHeader/         # LZHL 1.0，commit dfd96e2...
  build/                            # 生成的构建目录
  ohos-deps/
    x86_64/                         # curl、FreeType 的安装前缀，以及 ffmpeg/ 子目录
  logs/                             # 生成的日志
```

`ohos-app/entry/libs/<abi>/` 由同步脚本生成，已经被 `.gitignore` 排除。

## 3. 固定依赖版本

下表列出的内容用于让开发者从上游源码获取依赖。除许可文本外，这些第三方源码不随本仓库分发。

| 依赖 | 版本 / revision | 上游源码 |
| --- | --- | --- |
| SDL3 | 3.5.3；commit `27e6319091db1b4f88dd4e9600e57fd64830076d` | <https://github.com/libsdl-org/SDL> |
| SDL_image | 3.4.0；commit `ad58ecfc27a1bd09e510ceff8bbbdb1094806476` | <https://github.com/libsdl-org/SDL_image> |
| curl | 8.13.0；commit `1c3149881769e7bd79b072e48374e4c2b3678b2f` | <https://github.com/curl/curl> |
| FFmpeg | 8.1.2 | <https://ffmpeg.org/> |
| OpenAL Soft | 1.24.2 | <https://github.com/kcat/openal-soft> |
| FreeType | OpenHarmony mirror，commit `56d72944eeb873789ff3fd7a1e24cec5dac09649`（`OpenHarmony-v6.0-Release`） | <https://gitee.com/openharmony/third_party_freetype> |
| GLM | 1.0.1；commit `0af55ccecd98d4e5a8d1fad7de25ba429d60e863` | <https://github.com/g-truc/glm> |
| GLI | 参考构建使用 `gli-g-truc` header tree；旧配置记录的 g-truc/gli commit 为 `779b99ac6656e4d30c3b24e96e0136a59649a869` | <https://github.com/g-truc/gli> |
| DXVK native headers | commit `46a3bc018bcae408d49d3c500e4e536a11f6789a`（`fbraz3/dxvk`）；OHOS 只使用 `include/native/directx` 等编译头文件，不构建 DXVK 库 | <https://github.com/fbraz3/dxvk> |
| GameSpy SDK | commit `07e3d15c500415abc281efb74322ab6d9c857eb8` | <https://github.com/TheSuperHackers/GamespySDK> |
| LZHL | commit `dfd96e2ca64adaddb35dd4ebadd6add7d5586783` | <https://github.com/TheSuperHackers/lzhl-1.0> |

脚本会在仓库中提供 GLM/GLI 的 CMake 配置，通过 `NSBRIDGE_DEPS_ROOT` 指向工作区中的 `glm/` 和 `gli-g-truc/`。GLM/GLI 是 header-only。zlib 和 libc++ 由 HarmonyOS native SDK 提供；其他组件的许可说明见 [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md)。

## 4. 准备依赖

至少需要以下由开发者准备的构建产物：

- FFmpeg for x86_64：按第 5 节构建，安装到 `<workspace>/ohos-deps/x86_64/ffmpeg`。
- curl：按第 6 节构建，安装到 `<workspace>/ohos-deps/x86_64`。
- FreeType：把 FreeType 的 OHOS 静态构建安装到 `<workspace>/ohos-deps/x86_64`，使 `lib/cmake/freetype` 可供 CMake 查找。仓库当前未附带 FreeType 的自动构建脚本，需按 FreeType 自身的 CMake 说明准备。
- DXVK native headers：按第 3 节将 `fbraz3/dxvk` 提供到 `<workspace>/dxvk-headers`，使 `include/native/directx/d3d8.h` 存在；不构建或链接 DXVK 库。
- SDL3、SDL_image、GameSpy、LZHL、OpenAL Soft、GLM、GLI：按第 3 节 checkout 到上述目录。

`scripts/configure-engine.ps1` 会在配置前检查这些路径，并在缺少依赖时列出缺失项；它会把 DXVK 头文件路径传给 CMake。

## 5. 构建 FFmpeg（x86_64，MSYS2）

在 MSYS2 中，从仓库根目录执行：

```sh
export DEVECO_HOME='<DevEco Studio 安装目录的 Windows 形式路径>'
export NSBRIDGE_WORKSPACE=/<workspace>     # MSYS2 POSIX 路径
sh scripts/configure-ffmpeg-x86_64.sh
sh scripts/build-ffmpeg-x86_64.sh
```

可选：`export JOBS=6` 控制编译并行度。脚本使用 `tools/ohos-ffmpeg/` 中的包装器调用 DevEco 的 OHOS clang 和 LLVM 工具；FFmpeg 配置关闭网络、程序、编码器、封装器和硬件加速，只启用 file 协议。当前只提供 x86_64 的 FFmpeg 构建脚本和包装器。

## 6. 构建 curl（PowerShell）

```powershell
pwsh scripts/build-curl.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio 安装目录>'
```

这条命令构建并安装静态 curl（关闭 SSL/SSH/HTTP2 等）。它还会使用 HarmonyOS native SDK 中的 zlib（`CURL_ZLIB=ON`）。

## 7. 配置并构建引擎

```powershell
pwsh scripts/configure-engine.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio 安装目录>'
pwsh scripts/build-engine.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio 安装目录>'
```

也可以设置环境变量 `NSBRIDGE_WORKSPACE` 和 `DEVECO_HOME`，省略相应参数。PowerShell 脚本使用 Windows 路径形式；MSYS2 中的 FFmpeg 脚本使用 POSIX 路径形式，`DEVECO_HOME` 则保持 DevEco Studio 的 Windows 路径形式。

构建目标默认是 `z_generals`。`build-engine.ps1` 默认使用 4 个并行任务，可通过 `-Jobs` 修改。

## 8. 同步引擎库并构建应用

```powershell
pwsh scripts/sync-ohos-libs.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio 安装目录>'
```

脚本将以下库复制到 `ohos-app/entry/libs/x86_64/`：

- `libmain.so`
- `libSDL3.so`
- `libSDL3_image.so`
- `libgamespy.so`
- SDK 的 `libc++_shared.so`

随后用 DevEco Studio 打开 `ohos-app/`，在 DevEco Studio 中配置你自己的签名，选择 x86_64 设备/模拟器并构建 HAP。仓库不包含任何签名配置或 `.sign` 材料；当前也没有公开 HAP 构建脚本。应用 bundle name 为 `com.nitrogensnow.nsbridge`，签名配置需要与该 ID 对应。

应用工程默认启用 ArkTS 类型检查（`ohos-app/hvigor/hvigor-config.json5` 中的 `typeCheck`）；类型检查或 `.d.ts` 声明错误会使 HAP 构建失败。

## 9. 当前限制

- 本项目只支持 HarmonyOS 构建和运行；源码树保留的 Android/iOS 分支属于上游引擎，不是本项目的构建目标。OHOS 使用独立的触控适配，当前仍在迭代；Android/iOS 分支保留上游原有的触控行为。
- 仓库未提供可安装 HAP，也没有应用内数据导入界面。运行游戏需要你自行提供通过合法渠道取得的游戏数据。
- 仓库中的参考构建脚本仍以 x86_64 为主；开发环境已验证 arm64-v8a 真机运行，但完整的 arm64 依赖构建链未随本仓库提供，且未从全新 clone 完整重建。
- 不同屏幕比例、设备形态（包括 16:9、16:10 平板）下的操作适配仍在进行；实机演示视频（B 站）：<https://www.bilibili.com/video/BV1YbUDzKE51/>，视频文件不随本仓库分发。
- FFmpeg 构建脚本、编译包装器和同步脚本当前只覆盖 x86_64；arm64 真机验证使用的额外 arm64 依赖脚本未随本仓库提供。
- FreeType 等依赖需要手动准备，构建链不是完全自动化的“一条命令”流程。
- 源码预览审计未在全新 clone 上执行完整重建。

## 10. 许可证

引擎/桥代码和本仓库修改的主许可证是 [LICENSE.md](../LICENSE.md) 中的 GPLv3 + Electronic Arts additional terms。第三方组件和字体的许可见 [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md) 与 [third_party/licenses/](../third_party/licenses/README.md)。
