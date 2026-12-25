# LookPickerNext 滤镜适配源码

**Sony α7C 初代 · FW 2.03 · LookPickerNext V1.0.5-release**

本目录提供 Plus203 对滤镜界面、动画、输入和参数保存的适配源码、构建工具及模拟测试。底层滤镜加载与应用逻辑沿用 [Plus203 Patch6](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/V1.1-26122306-Patch6) 的预编译模块。这里没有底层引擎、其他插件或索尼固件的完整源码。

原插件项目 https://github.com/waisiwei17/sony-a7c-open-plugin 。请保留发布包内的 NOTICE、第三方声明和各组件许可。适配前请核对相应授权，限非商业使用。

## 独立版本

[模块更新日志](CHANGELOG.md) · [独立模块发布页](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/LookPickerNext-V1.0.5-release)

在本目录执行 `python3 version.py /路径/LookPickerNext.mod`。工具先校验容器，再读取版本。已收录的历史 Patch15 文件按 SHA-256 识别，其他未知文件不会被标成当前版。核验官方文件请比对发布校验值。

独立编号按主版本、次版本、修订号递增，分别对应不兼容变更、兼容新增功能和修复。测试版使用 -debug，正式版使用 -release。开发时修改 version.py 中的 VERSION，构建后更新 build.py 中的 RELEASE 校验值并重新验证。发布时同步更新本页、模块日志和下载链接。

## 列表裁剪

列表行共享纵向裁剪窗口，范围为屏幕坐标 43 至 363（不含下界 363）。图标移出窗口后复用控件。test_window.py 检查两个滚动方向的可见高度和父子关系。模拟器验证几何与时序，显示效果以实机为准。

## 机背转盘

滤镜显示时，机背转盘顺时针向下或增加数值，逆时针向上或减少数值。输入适配在 picker.s 的 rear_wheel，仅转换当前模块内的事件编号。test_wheel.py 覆盖实测顺逆各五格、快速转动、首尾循环、六项微调、旧编号及关闭后放行。

## 复现构建

下载独立发布页的 Source.zip 后，可从解压根目录运行 `python3 LookPicker/build.py baseline/Patch6.mod --verify`。编译工具要求见下文。仅使用 Git 仓库时，按以下步骤准备基线。

1. 从 [Patch6 发布页](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/V1.1-26122306-Patch6) 下载完整 SD 包。可直接传入 ZIP，或使用其中的 `SD卡根目录/mods/LookPicker.mod`。
2. 在本目录运行下方命令。需要 Python 3.9+、POSIX shell、支持 ARMv7 的 Clang、ld.lld、llvm-objcopy 和 llvm-nm。用环境变量 `CLANG` 指定编译器，`LLVM_BIN` 指定 LLVM 工具目录。默认使用 PATH。复现实测使用 Apple Clang 21.0.0 与 LLD 15.0.4。
3. 输出写到 `out/LookPickerNext.mod`，不会写入 SD 卡。首次复现请保留 `--verify`。修改源码后可省略该选项，输入基线仍须匹配。不同工具链可能产生不同二进制。

```sh
python3 build.py /path/to/A7C-Plus203-V1.1-26122306-Patch6-SD-20SFX.zip --verify
```

| 文件 | SHA-256 |
| --- | --- |
| Patch6 基线模块 | `5d17408ef273dacd4a5352ac8a7e17b1b8974351484b44c2fd21b25308b400bd` |
| V1.0.5-release 输出模块 | `d4667468abe25446f0d1f1a6f1e4d0e557cc0457b5a8629d00fcc20d30e9f85f` |
| 原整合版 Patch15 模块 | `4eaf3421ed38f8995bdafb0f1e4265cf7c3ac13871f73eae9710117a5f87bbe6` |

## 移植入口

| 文件 | 职责 |
| --- | --- |
| `picker.c` | 列表、微调、拨轮和触摸。先看 cadence、animate、keys 和 release_touch |
| `timeline.inc` | 原生动画对象的创建、推进、停止、销毁及停滞处理 |
| `native.inc`、`outline.inc`、`shapes.inc`、`style.inc` | 界面绘制、分批初始化、文字缓存与边框几何 |
| `prefs.inc`、`packs.inc` | 分包保存、内置选择延迟写入、预览名称映射 |
| `picker.s`、`picker.ld`、`look_style.py`、`smod.py` | 基线模块衔接、链接、重定位与容器校验 |

普通滚动用机身 WidgetCmnAnimate 推进，插件按帧更新行位置。同方向输入间隔不超过 90 ms 时取 8 帧，91～240 ms 取 12 帧，超过 240 ms 或首次输入取 18 帧。连续反向取 12 帧，同一事件跨两行取 8 帧。较大跨度直接定位。首尾循环为 26 帧，换包为 18 帧。移植时需同步检查计时回退、控件生命周期及触控区域。

其他整合版应先核对基线、结构布局、加载器、滤镜服务及按键分工。原生函数和模块偏移与 FW 2.03 及指定基线绑定。不能仅改文件名或跳过哈希检查来适配其他版本。建议先在独立分支移植交互逻辑，再接入目标工程自己的显示和输入接口。

## 可选模拟回归

先构建模块。在独立 Python 环境安装 Unicorn 2.x，再传入自行合法取得的 FW 2.03 库文件。源码包不含该文件。请另外下载 Patch26 完整安装 ZIP，供首次加载和换包测试读取其中的 12 个滤镜资源。

```sh
python3 -m pip install 'unicorn>=2,<3'
PLUS203_ZIP=/path/to/A7C-Plus203-V1.1-26122408-Patch26-release-SD-20SFX.zip python3 simulate.py /path/to/libObj.so
```

模拟器执行 ARM 代码和本地库中的相关动画函数，模拟屏幕调度、控件注册、资源和文件操作。覆盖分档边界、反向、时间回绕、换包、动画中断、FL2 边框及 450 次随机输入。实际屏幕帧率、机身稳定性和不同插件共存情况仍需实机确认。
