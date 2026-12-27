# Sony α7C Plus203

> **第一次安装请用 Plus203 的 G24 机身安装目录。** 上游默认目录含旧版 P39，安装后可能出现换包失败 `-28`。[SD-Boot 首次安装](docs/SD-BOOT.md) · [已安装用户的 G24 核验和修复](docs/G24-RECOVERY.md)

> **项目声明**　本仓库仅整合社区已有的插件与功能，未开发任何新功能。各项功能均由相应的原作者开发，详见[项目来源](#项目来源)与[致谢](#致谢)。

为初代 Sony α7C（ILCE-7C）整合的 SD 卡插件套件。取景时从左侧滑入选择滤镜，从右侧滑入切换 XPan 等九种画幅，也可以在同一屏查看直方图和电子水平仪。

**[下载公开版](https://github.com/starryshmily/Sony-A7C-Plus203/releases/latest)** · [安装与回退](docs/INSTALL.md) · [功能与操作](docs/FEATURES.md) · [更新日志](CHANGELOG.md) · [反馈问题](https://github.com/starryshmily/Sony-A7C-Plus203/issues/new/choose)

**[Patch68 Wi-Fi 预发布版](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/V1.1-26122408-Patch68-WiFi-RO)** · 支持无线导入和滤镜识别。安卓原图缓存修复单独提供源码，尚待手机实测。

| 兼容性 | 要求 |
| --- | --- |
| 机身 | Sony α7C 初代，型号 `ILCE-7C` |
| 原厂固件 | **Ver. 2.03**，可在「设置 → 版本 → 机身」查看 |
| 安装前提 | 机身已安装兼容的 SD-Boot，使用可正常启动的 FAT32 卡 |
| 公开版本 | [V1.1（26122408-Patch64-release）](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/V1.1-26122408-Patch64-release) · [ZIP 校验值](SHA256SUMS) · [卡端文件清单](MANIFEST.sha256) |

[钩子检查报告](HOOKS.md) 记录各模块声明的写入区间及相对上一公开版的变化。

> [!WARNING]
> **软格式化会永久删除匹配的 JPEG、RAW、视频及裁切副本。** 请先备份整卡。第一次确认只扫描，第二次确认立即删除。升级插件无需执行软格式化。

> [!IMPORTANT]
> 本仓库提供卡端整合包、使用文档和校验清单。压缩包不含机身引导安装程序。未安装 SD-Boot 或无法确认兼容性时，请先不要复制文件。
>
> 原插件项目 [waisiwei17/sony-a7c-open-plugin](https://github.com/waisiwei17/sony-a7c-open-plugin) 面向 **FW 2.00**。本项目参考 [FW 2.03 社区适配工作](https://github.com/yyffqq261020-yu/sony-a7c-fw203-adapter)。**两种固件的文件不能混用。** 「A7C II」仅指菜单风格，α7C II 和 α7CR 不在支持范围内。

## 本版更新

**V1.1（26122408-Patch64-release）**　新增[相机双曝](docs/FEATURES.md#相机双曝)。在原生 Mods 第一页「画幅遮罩」下方选择合成模式。第一张正常保存，第二张 JPEG 保存为合成图。

**升级前请将旧 mods 整个移出卡。** 音效后台服务已并入菜单服务，旧版 SfxCore.mod 不能与新版混装。

**首次选择外部滤镜包**　首行选「扫描」并按 OK，再左右选包并按 OK 载入。机身若仍加载内部旧驱动，仅更新卡端文件可能无法解决 JPEG 微调差异。详见[验证范围](docs/FEATURES.md#验证范围)。

在索尼初代 α7C 上，从取景画面左侧滑入或双击 Fn，就能边看画面边挑滤镜。首行左右换包，底栏直接微调，参数按滤镜分别保存。**动态帧率技术**会根据操作节奏自动调整滚动动画的总帧数，单次切换 18 帧、连续浏览 12 帧、快速拨轮 8 帧。慢选看细节，快拨找风格，屏幕刷新率保持不变。

| 用途 | 发布附件 |
| --- | --- |
| 完整安装或升级 | [A7C-Plus203-V1.1-26122408-Patch64-release-SD-20SFX.zip](https://github.com/starryshmily/Sony-A7C-Plus203/releases/download/V1.1-26122408-Patch64-release/A7C-Plus203-V1.1-26122408-Patch64-release-SD-20SFX.zip) |

整合包内的 `LookPicker.mod` 使用 V1.0.6-debug 滤镜列表修订版。此前单独发布的 [V1.0.5 模块与源码](https://github.com/starryshmily/Sony-A7C-Plus203/releases/tag/LookPickerNext-V1.0.5-release) 不含本次扫描修复，请勿覆盖整合包中的模块。

[滤镜使用指南](docs/FEATURES.md#滤镜与微调) · [启动日志](docs/INSTALL.md#导出启动日志)

## 功能概览

| 场景 | 主要功能 |
| --- | --- |
| 相机双曝 | 五种合成模式、40% 取景残影、连续两张组或单次停止 |
| 取景与构图 | 背屏 60 fps、直方图与水平仪同显、屏幕校色、九种画幅遮罩 |
| 存储卡 | 软格式化、清理后自动申请影像数据库修复 |
| 色彩与拍摄 | 机内滤镜、美肤效果、对焦包围、20 种可试听的快门音效 |
| 菜单与操控 | A7C II 风格三栏菜单、原生菜单触控、Fn 与 MENU 快捷键、边缘滑动 |
| 回放与输出 | 单指滑动翻页、回放焦点显示、跨文件夹自动裁切 JPEG 副本 |
| 实验性视频功能 | 视频全开门 3:2，默认关闭。[使用条件与限制](docs/FEATURES.md#视频全开门) |

> [!NOTE]
> **首次冷启动提示｜美肤效果与插件版本**
>
> 受机身原生菜单显示限制，首次冷启动后，「美肤效果」和「设置 → 版本 → 插件」的入口可能暂时不显示。请在拍摄画面连续完成一次 **打开 MENU → 关闭 MENU → 再次打开 MENU**，即按三次 MENU 键，共打开菜单两次。
>
> 上述操作只需做一次，无需为两个入口分别重复。根据实机反馈，后续日常使用及正常关机再开机后，打开一次 MENU 即可正常查看和使用。

## 快速开始

1. 确认机型、固件和引导状态，备份整卡。若之前使用过视频全开门，请先确认已正常关闭。
2. 下载 [Patch64 完整 ZIP](https://github.com/starryshmily/Sony-A7C-Plus203/releases/download/V1.1-26122408-Patch64-release/A7C-Plus203-V1.1-26122408-Patch64-release-SD-20SFX.zip)，按[安装指南](docs/INSTALL.md)选择升级或完整部署。GitHub 自动生成的 `Source code` 压缩包不含卡端安装文件。
3. 安全弹出后关机装卡。开机确认拍摄参数与按键正常，在「设置 → 版本 → 插件」核对构建号。

> [!WARNING]
> 第三方插件可能导致重启、菜单异常或数据丢失。重要拍摄前请先试拍并确认能正常回放。若连续重启或插件全部消失，请停止反复开机，保留备份和首次异常日志，参阅[故障处理](docs/INSTALL.md#故障处理)。

## 项目来源

Plus203 整合了多位开发者为初代 α7C 制作的插件。下表列出主要工程来源与参考资料，更多贡献记录见[第三方来源与许可](THIRD_PARTY_NOTICES.md)。

| 项目 | 贡献与参考范围 |
| --- | --- |
| [waisiwei17/sony-a7c-open-plugin](https://github.com/waisiwei17/sony-a7c-open-plugin) | α7C 原插件项目，提供插件功能设计与技术资料 |
| [yyffqq261020-yu/sony-a7c-fw203-adapter](https://github.com/yyffqq261020-yu/sony-a7c-fw203-adapter) | 初代 α7C 固件 2.03 的社区适配与验证资料 |
| [Tenderness-YU/a7c-look](https://github.com/Tenderness-YU/a7c-look/tree/cbd122955ad24a7522aef23e817859ad7831848b) | 本整合版使用的历史工程基础与 SD-Boot 资料 |

## 致谢

特别感谢 **AAA建材批发王总（龙门情报局）、玻璃茬子、cmsang、Darcy - 脱脂、Evan、Jerry、姜姜、vist、郑星星儿**（名字按首字母排序，排名不分先后）。

本项目收录的各项功能均出自原作者之手。我个人只在前人的成果上做了少量功能整合与适配工作，没有独立开发新的插件功能。每一项功能背后的创意、研究与开发，都应归功于相应的原作者。

在此，谨向**所有 Mod 作者和 A7C 交流群的全体群友**致以最崇高的敬意和最诚挚的感谢。感谢各位开发者投入时间与心血，愿意将研究成果分享给大家。也感谢群友们一次次试用、耐心记录问题、交流拍摄经验。正是因为有了各位的付出，我们才得以站在巨人的肩膀上，继续向前。

受篇幅所限，也因我对各项功能的开发历程了解有限，未能逐一列出所有作者的名字，深感抱歉。如有遗漏或署名不准确之处，欢迎通过 [GitHub Issues](https://github.com/starryshmily/Sony-A7C-Plus203/issues/new?title=补充或更正署名) 联系我，告知相关功能、作者署名或原项目链接。我会尽快核实并补充或更正。

再次感谢每一位为 α7C 开发插件、分享成果和贡献经验的朋友。

## 许可与反馈

各组件适用各自的许可和署名要求。原插件项目采用 **PolyForm Noncommercial 1.0.0**，相关材料受非商业使用和署名条款约束。历史工程另有 GPL 声明。引用、修改或分发前，请查看 [NOTICE](NOTICE) 和 [第三方来源及许可](THIRD_PARTY_NOTICES.md)。

如遇问题，请通过 [GitHub Issues](https://github.com/starryshmily/Sony-A7C-Plus203/issues) 提交机身型号、固件版本、插件构建号和复现步骤。请隐去序列号及个人信息。

本项目与 Sony Corporation 无隶属关系，未经其官方认证。文中商标归相应权利人所有。
