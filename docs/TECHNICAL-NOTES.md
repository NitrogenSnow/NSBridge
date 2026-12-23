# NSBridge 技术说明：旧 DirectX 8 RTS 引擎接入 HarmonyOS 的路径与取舍

> 基于版本：`v0.1.0-source-preview`（提交 `1d53918`）  
> 撰写日期：2026-12-23  
> 当前验证环境：HarmonyOS arm64-v8a 开发环境真机；x86_64 构建路径保留  
> 仓库形式：仅源代码，无 HAP/APK、无预编译库、无游戏数据

NSBridge 的目标不是从零写一个 RTS 引擎，而是把已经开源的《命令与征服：绝命时刻》（Command & Conquer: Generals – Zero Hour）引擎，以及社区已经做过的跨平台移植工作，继续接到 HarmonyOS 上。

这不是一份“完整移植成功”的报告。当前仓库仍是源码预览：没有可安装的 HAP，没有游戏数据，没有从全新 clone 完整重建的验证。本文更想讲清楚下面几件事：

- 现在实际做到哪一步，哪些已经验证、哪些还没有；
- 从 HarmonyOS 应用壳到渲染、音频、触控输入，整条技术路径怎样接起来；
- 为什么现阶段选择 `d3d8gles`，而不是先把 DXVK 跑起来；
- 哪些实现和经验可以被其他旧游戏移植项目参考。

文中的“我们”指 NSBridge 的当前继续开发工作，不包含 Electronic Arts、Huawei 或上游社区项目。项目与 Electronic Arts、Huawei 均无关联，也未获得它们的赞助或认可。

按项目已有披露：NSBridge 部分的新增和修改代码、文档由 AI（人工智能）生成，人类维护者负责需求提出、审核、测试、构建、签名与发布决定；上游 EA 与社区代码保留各自的作者、版权和许可证。本文的整理也按这一分工进行。

## 1. 起点：不是重写引擎，而是在已有开源代码上继续工作

NSBridge 的代码来源可以分成三层：

1. Electronic Arts 以 GPLv3 发布的 Command & Conquer Generals / Zero Hour 源代码，附 Electronic Arts additional terms；
2. TheSuperHackers/GeneralsGameCode、fbraz3/GeneralsX 等社区项目的修复和移植工作；
3. MYSOREZ/GeneralsZH-Android-Port 的 Zero Hour 工作树快照，基座 commit 为 `aeaaf33727eef5e4ba4ab11ccc9a3f7a75867a7e`。

NSBridge 是在这个基座上继续完善 HarmonyOS 适配。基座中已有的 OHOS 适配也随工作树保留；本仓库的 `engine/` 是当前 Zero Hour OHOS 构建实际使用的工作树子集，不是上游仓库所有平台目标的完整镜像。完整的来源和排除清单在 `docs/UPSTREAM.md`。

因此，阅读这个项目时，比较准确的理解是：

- SDL3 负责 HarmonyOS 平台层和 XComponent/NAPI 接入，这一部分是 SDL3 上游已有的能力；
- 引擎和渲染器来自 EA 的开源代码、社区移植和基座；
- NSBridge 主要做了 HarmonyOS 应用工程、构建脚本、arm64 真机验证、触控/HUD 适配、发布文档和版本组织，以及在既有基座上继续修补和验证；
- 本项目不会把上游完成的工作说成自己从零实现。

## 2. 整体技术路径

当前 OHOS 版本的主链路可以概括为：

```text
HarmonyOS Stage 应用（ArkTS 薄壳）
  └─ XComponent（Surface，libraryname=SDL3）
       └─ SDL3 3.5.3 的 HarmonyOS 平台层（上游）
            ├─ 窗口 / 显示 / 事件
            │    └─ SDL3Main、SDL3GameEngine
            ├─ 音频：OpenAL Soft 1.24.2 → SDL3 → OHAudio
            └─ 渲染：Direct3D 8 接口 → d3d8gles → GLES3
用户提供的游戏数据
  └─ 应用沙箱内的 GameData / BaseGenerals 等目录
```

这里有三条独立的接入线：

- **平台层**：HarmonyOS 的 XComponent 提供 Surface，SDL3 官方的 HarmonyOS 后端负责窗口、事件、NAPI、输入和音频设备；
- **渲染**：旧引擎仍然按 Direct3D 8 的接口绘制，由 `d3d8gles` 把 D3D8 调用翻译到 GLES3；
- **音频**：引擎通过 OpenAL API 发声，OpenAL Soft 的 SDL3 后端再走 SDL3 的 OHAudio 驱动。

这三条线不是各自独立的 demo，它们要共用同一套 SDL3 事件循环和窗口生命周期。选择这条链路的核心原则是：**尽量使用上游已经提供的平台能力，把 NSBridge 自己的平台代码控制在较小的范围内。**

## 3. 应用壳与启动链：只保留必要的 ArkTS

OHOS 应用里实际负责平台启动的 ArkTS 代码非常薄：

- `ohos-app/entry/src/main/ets/pages/Index.ets` 只有一个 Surface 类型的 XComponent，并指定 `libraryname: 'SDL3'`；
- `ohos-app/entry/src/main/ets/entryability/EntryAbility.ets` 在 `onCreate` 中调用 `sdl.provideArkTSObjects(...)`，把 Ability、权限、本地化、指针和输入法控制等对象交给 SDL3。

之后，NAPI 模块注册、XComponent 事件回调，以及从 ArkTS 到 `libmain.so` 的启动链，由 SDL3 的 HarmonyOS 后端完成。SDL3 官方 HarmonyOS 文档给出了完整流程：应用启动后，`libSDL3.so` 注册原生模块并接管 XComponent 回调；在 Surface 创建后，SDL 在 native 侧加载 `libmain.so`，再进入应用的主入口或 SDL main callbacks。

这意味着项目不需要自己维护一份 NAPI/XComponent 桥接层。对移植项目来说，这一点很重要：平台胶水代码越少，升级 SDL、排查启动失败和分析系统事件时需要维护的分支就越少。

### 3.1 数据目录与启动环境

OHOS 应用的初始工作目录和可写目录与桌面系统不同。当前 `SDL3Main.cpp` 在启动时用 `SDL_GetPrefPath` 取得应用内部文件目录，并在其中创建：

```text
<应用内部文件目录>/
  GameData/          # 游戏数据，作为启动后的工作目录
  BaseGenerals/      # base Generals 数据
  Command and Conquer Generals Zero Hour Data/
  fonts/
```

引擎随后切换到这个目录，并把 `HOME`、`CNC_GENERALS_PATH`、用户数据目录等环境变量指向对应位置。这样做的原因很直接：HarmonyOS 应用不能假设自己有一个可写的传统 `$HOME`，而旧引擎又大量依赖相对路径和用户数据目录。

目前没有面向普通用户的数据导入界面，也没有自动获取游戏数据的流程。用户需要自己准备合法取得的正版数据，并放到应用可访问的目录。这不是“缺失的下载功能”，而是当前源码预览刻意保留的边界：项目不包含、不托管、也不引导获取游戏资源。启动日志会打印实际使用的数据目录，便于开发时排查。

## 4. 为什么先用 d3d8gles，而不是 DXVK

这是当前版本最值得说明的一个取舍。

旧引擎的渲染接口围绕 DirectX 8。仓库的 `engine/cmake/dx8.cmake` 为不同平台选择了不同的后端：

| 平台 | 当前代码树中的渲染路径 |
| --- | --- |
| Windows | 原生 DirectX 8 SDK 路径 |
| Linux | DXVK native（Direct3D → Vulkan） |
| macOS | DXVK 2.6 构建，配合 MoltenVK |
| Android | DXVK 2.6（Direct3D → Vulkan），带移动 GPU 适配补丁 |
| HarmonyOS | 静态链接的 `d3d8gles`（Direct3D 8 → GLES3）；DXVK 只提供头文件 |

OHOS 的 CMake 分支只使用 DXVK 仓库的 `include/native` 等原生 DirectX 头文件，用来让 CompatLib 和 `d3d8gles` 编译通过；它不构建、不链接、也不随 HAP 分发 DXVK 库。代码树里能看到 DXVK 相关路径，并不等于 OHOS 版本在运行时用了 DXVK。

选择 `d3d8gles` 的理由，主要不是“性能更好”，而是当前阶段的风险控制：

1. **先建立一条完整的可运行基线。** 对第一次在 HarmonyOS 上跑通的项目，需要的是一条从应用启动、窗口、事件循环、渲染、音频到输入的完整链路。`d3d8gles` 只增加 D3D8 → GLES3 这一层转换，链路较短。
2. **DXVK 会引入新的验证面。** DXVK 路径是 D3D8 → Vulkan → 设备驱动，还要处理 Vulkan WSI、驱动差异、设备特定补丁等问题。Android 分支中保留了大量移动 GPU 相关补丁，这说明 DXVK 在移动端可以做，但需要持续维护和逐设备验证；OHOS 上目前没有足够的实测来证明应当先走这条路。
3. **GLES3 是当前可用的基线路径。** SDL3 官方 HarmonyOS 文档同时支持 GLES3 和 Vulkan。因此选择 d3d8gles 不是因为 HarmonyOS 不支持 Vulkan，而是因为在这一阶段的移植里，GLES3 路径更接近已有基座和现有渲染代码，先把这条路径走稳更实际。
4. **不把阶段性的风险取舍说成性能结论。** 目前没有 OHOS 上 DXVK 与 d3d8gles 的 A/B 数据，也没有帧率、启动时间或功耗对比。DXVK 未必更慢，`d3d8gles` 也未必更适合所有场景；这些需要等两条路径都能在同一版本、同一设备上稳定运行后再测。

后续如果要重新评估 DXVK，合理的做法是：先完成基础功能和一个可重复的测试场景，再比较功能覆盖、帧率、GPU 兼容性、启动和构建成本。现在就把“性能更好”或“驱动支持不足”写成结论，是不负责任的。

## 5. 音频：复用 OpenAL Soft 的 SDL3 后端

OpenAL Soft 本身没有 HarmonyOS 专用后端，但 SDL3 有 OHAudio 驱动。因此当前方案是：

- 继续让引擎使用 OpenAL API；
- 在 `engine/cmake/openal.cmake` 中为 OHOS 打开 OpenAL Soft 的 `SDL3` 后端，关闭它原有的其他平台后端；
- 把 OpenAL Soft 静态链接进 native 库，不单独安装或分发；
- 通过 SDL3 的音频子系统访问 HarmonyOS 的 OHAudio。

这里有一个很具体的 CMake 问题：SDL3 由同一个 CMake 工程中的 FetchContent 构建，`SDL3::SDL3` 目标已经存在；OpenAL Soft 自己的 `find_package(SDL3)` 又会调用 SDL3 生成的 config 文件，而该文件会导出/包含冲突的目标定义。为此项目增加了一个很小的包装文件 `engine/cmake/ohos-sdl3/SDL3Config.cmake`，它只向 OpenAL 报告已经存在的 `SDL3::SDL3` 目标，不重复包含导出文件。

这个包装文件对其他项目也有参考价值：当同一工程里有两个库都要 `find_package(SDL3)`，但 SDL3 已经由 FetchContent 定义目标时，可以优先检查是否也需要类似的“只报告已有目标”的 config 包装，而不是绕开 CMake 的目标系统。

音频的实际状态是：

- 开发环境真机上已经能出声，用户确认过；
- 当前没有专门的音频延迟、缓冲和欠载测量，因此不能给出“延迟多少毫秒”的结论；
- SDL 上游有一个关于 HarmonyOS OHAudio 和 `sample_frames`/延迟的 issue（[libsdl-org/SDL#16801](https://github.com/libsdl-org/SDL/issues/16801)）。这是一个值得后续核对的线索，但不能在未实测的情况下写成“本项目已经踩到这个坑”。需要结合当前固定的 SDL3 版本和具体设备再确认。

另外，当前代码不会为了“假装有声音”而强制使用 Null 音频驱动：如果 SDL3/OHAudio 打开失败，OpenAL 设备打开会失败，引擎会关闭音频，而不是静默地继续运行。

## 6. 触控与 HUD：旧 RTS 的输入层怎么改

游戏原本是鼠标和键盘优先的 RTS 操作。到了平板上，单纯的“把鼠标事件映射成触摸点”会带来几个问题：控件太小、手指会挡住画面、触控误触容易变成错误指令，而且不同设备的长宽比和握持方式不同。

当前开发版的 OHOS 触控适配包含：

- 在控制栏附近增加的 12 个逻辑按钮：0–9 编队、X 散开、路线点；
- 右手控制区、隐藏的虚拟摇杆、小地图点击/拖动；
- 建造摆放的取消按钮；
- 一个可编辑的 HUD 布局模式：按钮位置可以拖动，并保存到用户配置。

这些功能不是简单地把点击坐标分成几块，而是尽量把“画出按钮”和“命中按钮”统一到同一套几何定义里。

### 6.1 同一套几何，避免看得见却点不到

`TouchHudButtons.h` 同时服务两个位置：

- `W3DInGameUI.cpp` 的 2D 绘制；
- `SDL3GameEngine.cpp` 的触摸命中测试。

按钮的圆心、半径、间距和命中半径都用画面高度作为基准计算，而不是写死像素值；拖动后的偏移也以画面高度的比例保存。这样处理的原因是：不同分辨率和不同宽高比的平板，如果把 UI 像素硬编码，换个设备就可能出现绘制位置和触摸区域错位。共享一份几何定义，至少可以保证“画出的圆形”和“实际可点击的圆形”不会各自演化。

### 6.2 布局编辑与持久化

`TouchHudLayout.h` 保存 12 个按钮相对默认布局的 X/Y 偏移。偏移以画面高度的千分之一为单位，保存在用户 `Options.ini` 的 `GXHudLayout` 键里；下次启动时，`SDL3Main.cpp` 会读取它，并在 HUD 首次绘制前交给布局状态。偏移有范围限制，避免按钮被拖出可用区域。

进入布局编辑模式后，触点会优先交给编辑逻辑，而不是战场指令；编辑模式还会吞掉非 UI 的战场触点，避免拖动按钮时误下达命令或移动镜头。这个优先级处理是触控适配中很重要的一部分：按钮的可视化、命中、编辑状态和游戏输入必须按明确顺序处理，否则很容易出现“拖按钮结果选中了部队”这类问题。

当前的真机验证已经覆盖了 12 个按钮的自由位置编辑；其他触控细节、不同屏幕比例和状态保存仍在继续验证，所以 README 里把它们写成“仍在迭代”而不是“已经完成”。

### 6.3 为什么不在引擎里直接做一套全新的触控 UI

因为这样会同时引入两个大改动：既要改游戏的 HUD 渲染，又要改输入系统，还要处理原有鼠标路径的兼容。当前做法的思路是把 OHOS 的触控行为集中在几个新的头文件和平台分支中，尽量复用原有 HUD 控件和输入流程，并在需要的地方补上触摸命中、编辑和取消逻辑。这样更容易回答“这是 OHOS 触控问题，还是原引擎逻辑问题”，也更方便未来单独评估或替换。

## 7. 构建：版本固定，但不假装是一键流程

当前构建不是 clone 后执行一条命令就能完成的流程。仓库不包含未修改的第三方源码、预编译库、签名材料或 HAP；这些都需要开发者按 `docs/BUILD-OHOS.md` 自行准备。

参考构建环境为 Windows 上的 DevEco Studio 26.0.1.450、OpenHarmony/HarmonyOS native SDK（target/compatible SDK 5.0.4(16)），脚本使用 PowerShell 7，FFmpeg 交叉构建使用 MSYS2。主要依赖固定为：

| 依赖 | 当前参考版本 |
| --- | --- |
| SDL3 | 3.5.3 |
| SDL_image | 3.4.0 |
| curl | 8.13.0 |
| FFmpeg | 8.1.2 |
| OpenAL Soft | 1.24.2 |
| FreeType | OpenHarmony mirror（`OpenHarmony-v6.0-Release` 分支） |
| GLM | 1.0.1 |
| DXVK headers | 来自 `fbraz3/dxvk` 的 native DirectX 头文件（OHOS 仅用于编译） |

具体 commit 和获取方式见 `docs/BUILD-OHOS.md`。其他第三方组件（SDL_image、GameSpy SDK、LZHL 等）不随仓库分发，只保留了许可说明或配置脚本。

大致的构建流程是：

1. 在同一工作区准备好未修改的第三方源码，以及 FFmpeg、curl、FreeType 等构建产物；
2. 用 `scripts/configure-engine.ps1` 配置引擎，目标为 `z_generals`；启用 SDL3、OpenAL Soft、GLM、FFmpeg 和静态 curl；OHOS 的 DXVK 分支只检查头文件；
3. 用 `scripts/build-engine.ps1` 构建 native 库；
4. 用 `scripts/sync-ohos-libs.ps1` 把 `libmain.so`、`libSDL3.so`、`libSDL3_image.so` 等同步到 `ohos-app/entry/libs/<abi>/`；
5. 用 DevEco Studio 打开 `ohos-app/`，配置自己的签名，构建 HAP 并安装到设备/模拟器；
6. 把合法取得的游戏数据放到应用沙箱中的对应目录，启动游戏。

这条流程目前的限制需要明确写出：

- 仓库里的参考脚本以 **x86_64** 为主；
- 开发环境的 **arm64-v8a 真机**验证使用了额外的 arm64 依赖构建，但这些脚本没有随仓库提供；
- 尚未从全新 clone 完整重建；
- 仓库没有可安装的 HAP 和签名材料。

之所以保留这些限制，而不是用“构建脚本”把它包装成一条龙方案，是因为当前的构建依赖、许可证、签名和数据准备都不适合被一个脚本隐式处理。一个诚实的参考构建流程，比一个在陌生机器上跑不通的“一键构建”更有用。

## 8. 当前验证到哪一步

截至 2026-12-23，可以比较准确地说：

**已验证或已具备：**

- HarmonyOS arm64-v8a 开发环境真机运行；
- 基于 SDL3 官方 HarmonyOS 后端建立应用壳和 native 启动链；
- D3D8 → `d3d8gles` → GLES3 的渲染路径；
- OpenAL Soft → SDL3 → OHAudio 的音频路径，真机已经能出声；
- 12 个 HUD 触控按钮的自由布局编辑已在真机测试；
- 源码预览的许可证、上游来源、AI 生成说明和发布声明已经写入仓库；
- GitHub 与 AtomGit 均提供公开源码仓库和仅源码 Release。

**尚未验证或未提供：**

- 从全新 clone 开始的完整构建；
- 完整的 arm64 依赖构建脚本；
- 可安装的 HAP、应用商店版本或面向普通用户的数据导入流程；
- 音频延迟、缓冲和欠载的测量；
- DXVK 与 `d3d8gles` 在 HarmonyOS 上的 A/B 对比；
- 帧率、启动时间、功耗等性能数据；
- 不同屏幕比例、不同设备下的完整触控覆盖；
- 部分 HUD/操作细节的稳定性验证；
- base Generals、Android、iOS 等其他目标的构建与发布支持。

这也是为什么项目名称是“源码预览”，而不是“完整移植发行版”。

## 9. 哪些部分可以被其他项目参考

如果要从这个项目里拿走什么，以下部分比具体的引擎代码更有参考价值：

1. **平台层先用上游。** SDL3 的 HarmonyOS 后端已经包含 NAPI、XComponent、OHAudio 和事件处理，应用侧只保留最小 ArkTS 壳。对旧引擎移植来说，少写一层平台胶水通常比“完全控制启动链”更重要。
2. **渲染后端要能被隔离。** `dx8.cmake` 用平台分支明确区分 Windows DX8、Linux/macOS/Android DXVK 和 OHOS 的 d3d8gles；OHOS 只消费 DXVK 头文件，不链接 DXVK 库。把“运行时后端”和“编译时的 DirectX 头文件”分开，可以避免构建树里出现 DXVK 就被误认为已经使用 DXVK。
3. **先做风险较低的基线，再评估更复杂的路径。** d3d8gles 与 DXVK 不是“谁更先进”的问题，而是当前阶段要在调试成本、功能覆盖和性能之间怎样排序。没有测试数据前，不应把取舍写成性能结论。
4. **音频适配优先找现成后端。** OpenAL Soft 的 SDL3 后端和那个小型 `SDL3Config.cmake` 包装，解决的是“已有库之间如何复用平台后端”的问题；这种思路可以用于其他依赖某个平台音频/窗口后端的旧库。
5. **触控布局参数化。** 以屏幕高度比例为坐标、保存到用户配置、绘制与命中共用几何定义、编辑模式有明确的输入优先级，这些做法不局限于 Generals，也可以用于其他需要可调节触控布局的旧游戏。
6. **把验证边界写进仓库。** 版本固定、构建限制、需要的正版数据、没有提供的二进制、AI 生成说明、上游许可证，都应该和代码一起存在。否则，读者很容易把“能在演示视频里运行”误认为“拿到仓库就能一键复现”。

需要说明的是，`engine/` 里的引擎代码、Graphics 适配和具体输入逻辑是建立在上游 GPL 代码上的，不能脱离许可证和上游依赖随意复制；上面列出的只是设计思路和实现方式上的参考。

## 10. 复盘：做对了什么，接下来补什么

从结果看，有几件事对当前阶段帮助较大：

- **先确定边界，再推进功能。** 没有把“源码预览”包装成完整产品，也没有把“未验证”写成“已支持”，这让当前仓库的功能和声明能够对得上。
- **复用上游 SDL3 平台层。** 没有重写 NAPI/XComponent，也没有自己实现 HarmonyOS 音频驱动，减少了需要长期维护的平台代码。
- **先跑通一条基线链路。** d3d8gles、OpenAL Soft/SDL3 和薄的 ArkTS 壳组合起来，让应用启动、渲染、音频和输入能在同一套 SDL3 事件循环下被验证。
- **把触控布局做成用户可编辑的参数。** 这比单纯把桌面布局按比例缩小更接近平板实际使用方式。
- **把来源、许可证和 AI 分工写清楚。** 这些信息如果不写，后续读者无法判断哪些是上游工作、哪些是 NSBridge 的继续开发。

接下来最需要补的，不是更多操作花样，而是**可重复性**：

- 从全新 clone 完整构建一次的流程，以及 arm64 构建脚本；
- 基础启动/渲染/音频 smoke test，降低每次改动都要手动确认的成本；
- 音频延迟、缓冲、欠载的实测，以及固定设备上的帧率/启动时间记录；
- 用同一版本的 DXVK 与 d3d8gles 做 A/B，而不是凭架构猜性能；
- 更完整的触控布局和不同屏幕比例的回归测试；
- 在考虑发布 HAP 之前，完成许可证、商标、数据准备和商店政策的审查。

## 11. 实机演示视频

**B 站视频：** [命令与征服-绝命时刻转鸿蒙系统移动端](https://www.bilibili.com/video/BV1YbUDzKE51/)

本仓库不包含视频文件。

## 12. 仓库、版本与参考资料

**仓库：**

- GitHub：<https://github.com/NitrogenSnow/NSBridge>
- AtomGit：<https://atomgit.com/NitrogenSnow/NSBridge>
- 源码标签/Release：`v0.1.0-source-preview`  
  GitHub Release：<https://github.com/NitrogenSnow/NSBridge/releases/tag/v0.1.0-source-preview>  
  AtomGit Release：<https://atomgit.com/NitrogenSnow/NSBridge/releases/tag/v0.1.0-source-preview>

**项目文档：**

- [README](https://github.com/NitrogenSnow/NSBridge/blob/v0.1.0-source-preview/README.md)
- [HarmonyOS 构建说明](https://github.com/NitrogenSnow/NSBridge/blob/v0.1.0-source-preview/docs/BUILD-OHOS.md)
- [上游来源与修改记录](https://github.com/NitrogenSnow/NSBridge/blob/v0.1.0-source-preview/docs/UPSTREAM.md)
- [发布与合规说明](https://github.com/NitrogenSnow/NSBridge/blob/v0.1.0-source-preview/docs/RELEASE-STATEMENT.md)

**上游和参考项目：**

- [SDL](https://github.com/libsdl-org/SDL) 与 [SDL3 HarmonyOS 文档](https://wiki.libsdl.org/SDL3/README-harmonyos)
- [OpenAL Soft](https://github.com/kcat/openal-soft)
- [MYSOREZ/GeneralsZH-Android-Port](https://github.com/MYSOREZ/GeneralsZH-Android-Port)
- [TheSuperHackers/GeneralsGameCode](https://github.com/TheSuperHackers/GeneralsGameCode)
- [fbraz3/GeneralsX](https://github.com/fbraz3/GeneralsX)
- [fbraz3/dxvk](https://github.com/fbraz3/dxvk)（OHOS 当前只使用其 DirectX 头文件）
- [SDL 上游 issue #16801](https://github.com/libsdl-org/SDL/issues/16801)（HarmonyOS OHAudio 延迟讨论，作为待验证线索）

## 13. 归属、许可证与 AI 说明

NSBridge 是对既有开源代码的继续开发，不是从零实现的引擎。原始引擎及社区代码的版权、署名和许可证仍归 Electronic Arts 及各上游项目与贡献者所有；本仓库不主张对这些上游工作的所有权。NSBridge 在本仓库中的修改按 GPLv3 + Electronic Arts additional terms 提供，完整条款见仓库的 `LICENSE.md`。

本项目不包含、也不分发 Command & Conquer: Generals / Zero Hour 的任何游戏数据。使用本项目运行游戏需要自行准备通过合法渠道取得的正版副本及数据。

NSBridge 部分的程序员为 AI（人工智能）：NSBridge 的新增和修改代码、文档由 AI 构建/编写，人类维护者负责需求提出、审核、测试、构建、签名与发布决定。上游 Electronic Arts 及各社区项目的源码不属于本项目的 AI 生成内容，其版权、署名和许可证仍归各自权利人。
