# LookPickerNext 独立模块更新日志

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
