# NOTICE · 来源与许可

本源码包对应公开发布包 **A7C LOOK v0.11.14**（https://github.com/zxc8023xiao-cell/a7c-look-focus-dualexp ）。自研部分按 MIT 发布（见 LICENSE）。

## 自研代码

- `mod-src/dbl_mod.c`：机内双曝 DblExp（v0.11.14）
- `v2-build/src/*`（`fb.c`、`look_ui.c` 、`look_menu.*` 等）：A7C LOOK UI 与闭环对焦包围引擎
- `mod-src/fbracket_mod.c`、`zvc_ui_mod.c`、`zvc_push_trampoline.S`：MLV2 入口/运行时适配
- `tools/build_*.py`：按原构建流程整理的可移植重建脚本（本次从源码重建两个 mod，SHA-256 与发布成品逐字节一致）

## 第三方/来源声明

1. `mlv2/pack_smod.py`：文件头注明 *Self-contained MIT SMOD v1/v2 packer ... Derived from ivica00/bionz-x-research (MIT, commit 5fcef14f0c441312f91a66c4a91d5572081e1b00)*。保留其原文件头。
2. `refs/prism/fp_jpeg.h`：来自原开发机的 `refs/prism/` 参考目录；文件头**没有单独许可证声明**。它被 `mod-src/dbl_mod.c` 引用（JPEG 解码/编码）。若要公开再分发本源码包，请先确认该文件来源/原作者授权，或替换为你有权使用的 JPEG 编解码实现。
3. 思路/研究参考（非本包代码）：
   - MLV2 / sony-a7c-open-plugin / a7c_boot 等 A7C 模组框架（waisiwei 等）
   - nolan2628/ZVE10-Plugin（FocusBracket/FocusDrive 思路）
   - PCIEARIA/A6400-Extra-Menu（机内双曝光思路）
   - A6400 社区关于 `MprIf::WriteStill` / `VdfIf::update_osd` 的公开研究
4. 本包**不包含** Sony 固件本体或 loader 二进制；只含源码文本、脚本、及本项目的两个 `.mod` 成品。

## 安全/兼容

仅 Sony ILCE-7C / FW 2.00 + MLV2。修改相机内存/挂原生函数存在风险，非官方；请先备份卡并自行承担。
