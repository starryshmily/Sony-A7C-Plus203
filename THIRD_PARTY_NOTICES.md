# 第三方来源与许可

Plus203 是面向初代 Sony α7C FW 2.03 的社区整合项目。发布包包含历史工程、社区备份中的预编译模块和素材。以下记录区分工程来源、参考资料和社区致谢。

## 原插件与固件适配

| 来源 | 使用或参考范围 | 许可资料 |
| --- | --- | --- |
| [waisiwei17/sony-a7c-open-plugin](https://github.com/waisiwei17/sony-a7c-open-plugin) | α7C FW 2.00 原插件、功能设计与项目文档 | [LICENSE](https://github.com/waisiwei17/sony-a7c-open-plugin/blob/main/LICENSE) · [NOTICE](https://github.com/waisiwei17/sony-a7c-open-plugin/blob/main/NOTICE) · [上游第三方声明](https://github.com/waisiwei17/sony-a7c-open-plugin/blob/main/THIRD_PARTY_NOTICES.md) |
| [yyffqq261020-yu/sony-a7c-fw203-adapter](https://github.com/yyffqq261020-yu/sony-a7c-fw203-adapter/tree/12801d5eeff1e407af85f831cf7e6b8d50b353ca) | FW 2.03 适配和验证参考 | [LICENSE](notices/fw203/LICENSE) · [NOTICE](notices/fw203/NOTICE) · [第三方声明](notices/fw203/THIRD_PARTY_NOTICES.md) |
| [Tenderness-YU/a7c-look](https://github.com/Tenderness-YU/a7c-look/tree/cbd122955ad24a7522aef23e817859ad7831848b) | 历史工程与 SD-Boot 工作基础 | [历史工程许可声明](LICENSE-a7c-look.txt) · [GPL v3 全文](https://www.gnu.org/licenses/gpl-3.0.html) |

原插件及适配项目中的受许可材料适用 PolyForm Noncommercial 1.0.0。引用时请保留原项目链接和 [Required Notice](NOTICE)。请勿将受非商业条款约束的材料用于收费代装、销售或商业捆绑。涉及预编译组件的再次分发，请先核对原作者的书面授权要求。

历史工程的 GPL-3.0-only 声明仅说明该工程的许可。独立插件、滤镜、音效与其他第三方文件各自保留原有权利。当前仓库未提供全部组件的对应源码和逐项授权文件。公开下载不代表取得全部材料的再分发许可。

## 贡献记录

依据[原插件项目的致谢记录](https://github.com/waisiwei17/sony-a7c-open-plugin/tree/fcf17904541ae5b68d17af78f17022c5ffd4f98a)，感谢 [jerry（@jbera123）](https://github.com/jbera123) 对 `zvc_fl4.ko` 和 `OpenGate32.mod` 的贡献，感谢 [@reproducepark](https://github.com/waisiwei17/sony-a7c-open-plugin/pull/5) 对美肤菜单的贡献。感谢 [@yyffqq261020-yu](https://github.com/yyffqq261020-yu) 的固件适配工作，以及 [tinthien7918/sony-a7c-lut-and-menu](https://github.com/tinthien7918/sony-a7c-lut-and-menu) 提供的 FW 2.03 研究参考。

[FW 2.03 适配项目的原始声明](notices/fw203/THIRD_PARTY_NOTICES.md) 另列其研究、工具及依赖来源。该目录按适配项目提交 `12801d5` 保留原文，文中的「本项目」指该适配项目。[上游源码清单](notices/fw203/SOURCE_MANIFEST.sha256) 仅用于追溯该提交。校验 Plus203 卡端文件请使用[本版清单](MANIFEST.sha256)。

如署名、来源或许可记录有误，请通过 [Issues](https://github.com/starryshmily/Sony-A7C-Plus203/issues) 提供涉及的文件名、发布版本和原始来源链接，以便核对和修订。

## 相机双曝

DblExp.mod 基于 [A7C LOOK v0.11.14](https://github.com/zxc8023xiao-cell/a7c-look-focus-dualexp) 的双曝源码适配 FW 2.03，感谢原作者与社区移植测试者。原项目自研部分采用 [MIT 许可](notices/dblexp/LICENSE)。[上游说明](notices/dblexp/NOTICE.md) 中的 FW 2.00 适用范围指原项目。上游引用的 JPEG 编解码头文件 fp_jpeg.h 未单列许可证。本包仅包含适配后的双曝模块，未附第三方移植包及其源码。
