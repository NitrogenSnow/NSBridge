# 构建脚本说明

这里的脚本是从开发工作区整理出来的**参考构建脚本**，本机绝对路径已移除。它们不会下载第三方源码或游戏数据，也不会配置签名。完整环境、依赖版本和步骤见 [docs/BUILD-OHOS.md](../docs/BUILD-OHOS.md)。

## 脚本清单

| 脚本 | 运行环境 | 作用 |
| --- | --- | --- |
| `build-curl.ps1` | PowerShell 7 / Windows | 构建并安装静态 curl 到 `ohos-deps/<abi>` |
| `configure-engine.ps1` | PowerShell 7 / Windows | 检查依赖并配置引擎 CMake（Ninja） |
| `build-engine.ps1` | PowerShell 7 / Windows | 构建设定目标，默认 `z_generals` |
| `sync-ohos-libs.ps1` | PowerShell 7 / Windows | 将引擎和共享库复制到 `ohos-app/entry/libs/<abi>` |
| `configure-ffmpeg-x86_64.sh` | MSYS2 / shell | 配置 x86_64 的 FFmpeg 静态交叉构建 |
| `build-ffmpeg-x86_64.sh` | MSYS2 / shell | 编译并安装 FFmpeg |
| `cmake/glmConfig.cmake` | CMake | 从 `NSBRIDGE_DEPS_ROOT/glm` 提供 header-only GLM 目标 |
| `cmake/gliConfig.cmake` | CMake | 从 `NSBRIDGE_DEPS_ROOT/gli-g-truc` 提供 header-only GLI 目标 |

PowerShell 脚本用 `-WorkspaceRoot`（或环境变量 `NSBRIDGE_WORKSPACE`）指定工作区，用 `-DevEcoHome`（或环境变量 `DEVECO_HOME`）指定 DevEco Studio 安装目录。默认工作区是仓库目录的上一级。

示例：

```powershell
pwsh scripts/build-curl.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio>'
pwsh scripts/configure-engine.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio>'
pwsh scripts/build-engine.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio>'
pwsh scripts/sync-ohos-libs.ps1 -Arch x86_64 `
  -WorkspaceRoot '<workspace>' -DevEcoHome '<DevEco Studio>'
```

FFmpeg 脚本需要在 MSYS2 中设置 `NSBRIDGE_WORKSPACE`（MSYS2 POSIX 路径）和 `DEVECO_HOME`（DevEco Studio 的 Windows 路径形式），然后执行：

```sh
sh scripts/configure-ffmpeg-x86_64.sh
sh scripts/build-ffmpeg-x86_64.sh
```

`tools/ohos-ffmpeg/` 中的包装器通过 `DEVECO_HOME` 找到 OHOS clang/LLVM 工具。

## 前置条件

- OHOS 构建需要 `fbraz3/dxvk` 的 DirectX 头文件（仅头文件，不构建 DXVK 库）；将其放到工作区的 `dxvk-headers/`，`configure-engine.ps1` 会检查并传给 CMake。
- 参考工作区的依赖目录结构、固定版本和来源见 [docs/BUILD-OHOS.md](../docs/BUILD-OHOS.md)。
- FreeType 需要先按文档安装到 `ohos-deps/<abi>`，使 `lib/cmake/freetype` 可供 CMake 查找；仓库没有提供 FreeType 的自动构建脚本。
- x86_64 的 FFmpeg 脚本和包装器可用；`arm64-v8a` 参数虽然出现在引擎脚本中，但没有验证过的 arm64 依赖链，也没有 arm64 FFmpeg 包装器。
- 构建 HAP 需要在 DevEco Studio 中使用你自己的签名配置。本仓库不包含签名材料，也不包含 HAP/模拟器安装/数据推送脚本。

这些脚本不是完整的依赖引导器，也没有在全新 clone 上验证“一条命令完成构建”；如遇到路径或版本差异，请按实际环境调整后贡献修复。
