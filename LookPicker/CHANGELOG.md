# LookPickerNext 独立模块更新日志

## V1.0.0-release

首次为 Plus203 滤镜适配模块独立编号。版本标识写在 LookPickerNext.mod 内，原生菜单仍显示「滤镜」。与整合版 V1.1（26122406-Patch15-release）中的滤镜功能相同，仅新增版本标识并更新容器校验值。已安装 Patch15 的用户无需替换。

适用于初代 ILCE-7C、FW 2.03 及兼容的 Plus203 SD-Boot 环境。依赖现有滤镜服务与资源。其他整合项目请先核对兼容性。此编号只代表 Plus203 的适配版本，与上游滤镜引擎、索尼固件和整合包分别管理。

- MOD 包用于单独替换。先确认视频全开门关闭，将原有的 `LookPicker.mod` 备份并移出卡上 mods 目录，再复制 `mods/LookPickerNext.mod`。**两个文件不可共存**，否则可能重复加载。升级已有的 Next 时按原路径替换。原整包清单中的该文件校验值将不再匹配，请使用独立包校验值核对该文件。回退时先移出 Next，再恢复原文件。
- Source 包提供适配源码与测试，构建仍需 Patch6 基线。运行 `python3 LookPicker/version.py /路径/LookPickerNext.mod` 可查看独立版本，也能识别未编号的原版 Patch15。机内版本页仍显示整合包版本。
- 已做二进制差异核对与 ARM 模拟回归，带版本标识的文件未单独装机测试。

原插件项目 https://github.com/waisiwei17/sony-a7c-open-plugin 。请保留署名和许可声明，限非商业使用。
