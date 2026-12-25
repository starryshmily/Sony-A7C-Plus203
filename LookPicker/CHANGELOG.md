# LookPickerNext 独立模块更新日志

## V1.0.5-release · 滤镜换包与首次加载

- 首行左右换包时，新旧列表整列横移，动画调整为 18 帧。连续反向操作时复用列表控件。
- 首次加载分步扫描和校验滤镜包，降低按下方向键或 OK 时黑屏重启的风险。读取失败或取消时停止加载。
- 保留转盘、触控、每个滤镜的独立微调、列表边缘裁剪和 18／12／8 帧动态滚动。帧数随操作节奏变化，屏幕刷新率不变。

适用于初代 Sony α7C FW 2.03，需已有兼容 SD-Boot、滤镜服务与资源。Patch26 整合包已包含相同模块。仅升级滤镜时，关闭视频全开门，备份并移出旧滤镜模块，再把 `LookPickerNext.mod` 放入 `mods/`。请勿同时保留两个版本。

Source.zip 供开发者移植，内含适配源码、测试和复现构建所需的 Patch6 基线。请勿把源码包或基线安装到卡上。

## V1.0.3-release · 修复滤镜列表上下边缘跳变

上下浏览滤镜时，新图标随滚动从边界逐步露出，旧图标逐步移出。文字、序号、星号和边框同步移动，全程保持原有亮度。

### 更新内容

- 修复顶部或底部过早空出一行、随后整行突然出现的问题。列表使用固定窗口裁剪，等图标完全移出窗口后再复用该行。
- 撤掉 V1.0.2-debug 试用的透明度渐变。该测试版未公开发布。
- 保留机背转盘、方向键、触控、六项微调和独立参数记忆。普通滚动仍按操作节奏使用 18、12 或 8 帧，首尾循环与换包保留独立动画。

### 下载与安装

- [LookPickerNext.mod](https://github.com/starryshmily/Sony-A7C-Plus203/releases/download/LookPickerNext-V1.0.3-release/LookPickerNext.mod) 供已安装兼容 Plus203 SD-Boot、滤镜服务和资源的初代 α7C FW 2.03 用户使用。Patch16 已包含此模块，无需另装。
- [源码 ZIP](https://github.com/starryshmily/Sony-A7C-Plus203/releases/download/LookPickerNext-V1.0.3-release/LookPickerNext-V1.0.3-release-Source.zip) 供开发者适配。参考交互逻辑只需阅读源码，重建同一模块需要包内的构建脚本、Patch6 基线以及本机编译工具。请勿把源码包复制到 SD 卡。

确认视频全开门关闭，备份原模块并移出 mods，再放入 LookPickerNext.mod。两个滤镜模块不可共存。回退时先移出新版，再恢复原文件。

### 验证范围

用户已在初代 α7C 上确认 V1.0.3-debug 的滚动效果。实测时沿用整合包文件名 LookPicker.mod。正式版仅调整版本标识、存放位置和容器校验值，未单独装机复测。通过 30 Hz 与 60 Hz 调度模拟、双向裁剪几何检查、450 次随机滚动及转盘和微调回归测试。

工程包不含预编译底层引擎的对应源码、索尼固件或其他插件源码。运行模拟需自备 FW 2.03 的 libObj.so。

原插件项目 https://github.com/waisiwei17/sony-a7c-open-plugin 。请保留署名及许可声明，限非商业使用。

## V1.0.1-release · 机背转盘修复

初代 Sony α7C（ILCE-7C，FW 2.03）现在可以用 **OK 键周围的控制转盘** 浏览滤镜和调整参数。需已安装兼容的 Plus203 SD-Boot、滤镜服务和资源。

- 左侧列表顺时针向下，逆时针向上，支持首尾循环。选中滤镜后按右键进入底栏，左右键切换参数，转盘调节数值，强度每格调整 10 个百分点。
- 保留方向键、触控、分滤镜保存和 18／12／8 帧动态滚动。滤镜页关闭后，转盘交回相机处理。
- 修复实机转盘事件未被识别的问题。实测使用原整合包文件名 `LookPicker.mod` 的 debug 版。正式模块仅版本标识和容器校验值变化，独立文件名 `LookPickerNext.mod` 尚未另行实机验证。

### 下载与安装

| 附件 | 用途 |
| --- | --- |
| MOD.zip | 安装包，含模块、校验清单和版本查询工具 |
| LookPickerNext.mod | 单个模块，放入 SD 卡的 mods 目录 |
| Source.zip | Next 全部适配源码、构建工具和测试，需自备 Patch6 基线 |
| Project.zip | 完整适配工程，另含 Patch6 预编译基线，具备工具链即可离线构建 |

确认视频全开门关闭并备份原模块。将旧 `LookPicker.mod` 移出 SD 卡的 mods 目录，再安装 `LookPickerNext.mod`。**两个模块不可共存。** 已使用 Next 的用户直接替换同名文件。回退时移出新版并恢复备份。独立升级后请用本版校验值核对模块，机内整合包版本保持不变。

完整工程包含本项目对滤镜的全部适配代码。底层引擎沿用 Patch6 预编译模块，未提供对应引擎源码、索尼固件或其他插件源码。模拟需另备 FW 2.03 的 libObj.so。

原插件项目 https://github.com/waisiwei17/sony-a7c-open-plugin 。请保留署名与许可声明，限非商业使用。

## V1.0.0-release

首次为 Plus203 滤镜适配模块独立编号。版本标识写在 LookPickerNext.mod 内，原生菜单仍显示「滤镜」。与整合版 V1.1（26122406-Patch15-release）中的滤镜功能相同，仅新增版本标识并更新容器校验值。已安装 Patch15 的用户无需替换。

适用于初代 ILCE-7C、FW 2.03 及兼容的 Plus203 SD-Boot 环境。依赖现有滤镜服务与资源。其他整合项目请先核对兼容性。此编号只代表 Plus203 的适配版本，与上游滤镜引擎、索尼固件和整合包分别管理。

- MOD 包用于单独替换。先确认视频全开门关闭，将原有的 `LookPicker.mod` 备份并移出卡上 mods 目录，再复制 `mods/LookPickerNext.mod`。**两个文件不可共存**，否则可能重复加载。升级已有的 Next 时按原路径替换。原整包清单中的该文件校验值将不再匹配，请使用独立包校验值核对该文件。回退时先移出 Next，再恢复原文件。
- Source 包提供适配源码与测试，构建仍需 Patch6 基线。运行 `python3 LookPicker/version.py /路径/LookPickerNext.mod` 可查看独立版本，也能识别未编号的原版 Patch15。机内版本页仍显示整合包版本。
- 已做二进制差异核对与 ARM 模拟回归，带版本标识的文件未单独装机测试。

原插件项目 https://github.com/waisiwei17/sony-a7c-open-plugin 。请保留署名和许可声明，限非商业使用。
