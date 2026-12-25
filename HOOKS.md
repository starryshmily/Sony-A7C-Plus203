# SMOD 钩子检查报告

16 个模块，20 个声明钩子。参考地址及同一动态库内的相对区间均无重叠。

仅检查模块声明，无法排除运行时动态写入或事件处理冲突。区间含起点、不含终点。

## 与 A7C-Plus203-V1.1-26122408-Patch26-release-SD-20SFX.zip 对比

- 地址与长度不变，补丁记录更新 mods/MenuA7C2_sfx4.mod #1
- 地址与长度不变，补丁记录更新 mods/MenuA7C2_sfx4.mod #2
- 地址与长度不变，补丁记录更新 mods/MenuA7C2_sfx4.mod #3
- 地址与长度不变，补丁记录更新 mods/MenuA7C2_sfx4.mod #4
- 地址与长度不变，补丁记录更新 mods/MenuA7C2_sfx4.mod #5
- 新增 mods/MenuA7C2_sfx4.mod #6 libObj.so+0x618040 (0x06318040, 12 B)
- 新增 mods/MenuA7C2_sfx4.mod #7 libObj.so+0x61814C (0x0631814C, 12 B)
- 新增 mods/MenuA7C2_sfx4.mod #8 libObj.so+0x618208 (0x06318208, 12 B)
- 移除 mods/MenuTouchFull.mod #1 libObj.so+0x618040 (0x06318040, 12 B)
- 移除 mods/MenuTouchFull.mod #2 libObj.so+0x61814C (0x0631814C, 12 B)
- 移除 mods/MenuTouchFull.mod #3 libObj.so+0x618208 (0x06318208, 12 B)

## 地址登记表

| 模块 | 序号 | 参考地址区间 | 长度（字节） | 动态库 | 相对偏移 |
|---|---:|---|---:|---|---|
| mods/AlbumSwipe.mod | — | 无声明 | 0 | — | — |
| mods/AspectCrop.mod | — | 无声明 | 0 | — | — |
| mods/DualHud203.mod | 1 | 0x062E979A–0x062E97A6 | 12 | libObj.so | 0x5E979A |
| mods/DualHud203.mod | 2 | 0x15E2B0A8–0x15E2B0B0 | 8 | viewUnified2.so | 0x8450A8 |
| mods/DualHud203.mod | 3 | 0x15E2AEE8–0x15E2AEF0 | 8 | viewUnified2.so | 0x844EE8 |
| mods/DualHud203.mod | 4 | 0x1582AC7C–0x1582AC86 | 10 | viewUnified2.so | 0x244C7C |
| mods/DualHud203.mod | 5 | 0x1582ACAE–0x1582ACBA | 12 | viewUnified2.so | 0x244CAE |
| mods/DualHud203.mod | 6 | 0x1586547A–0x15865482 | 8 | viewUnified2.so | 0x27F47A |
| mods/DualHud203.mod | 7 | 0x158654B4–0x158654BC | 8 | viewUnified2.so | 0x27F4B4 |
| mods/LookPicker.mod | 1 | 0x065A1894–0x065A18A0 | 12 | libObj.so | 0x8A1894 |
| mods/MenuA7C2_sfx4.mod | 1 | 0x0659FFD6–0x0659FFE0 | 10 | libObj.so | 0x89FFD6 |
| mods/MenuA7C2_sfx4.mod | 2 | 0x05E1E404–0x05E1E410 | 12 | libObj.so | 0x11E404 |
| mods/MenuA7C2_sfx4.mod | 3 | 0x15B7A684–0x15B7A690 | 12 | viewUnified2.so | 0x594684 |
| mods/MenuA7C2_sfx4.mod | 4 | 0x07DD32C4–0x07DD32D0 | 12 | libmpr.so | 0x85D2C4 |
| mods/MenuA7C2_sfx4.mod | 5 | 0x15A65C84–0x15A65C8C | 8 | viewUnified2.so | 0x47FC84 |
| mods/MenuA7C2_sfx4.mod | 6 | 0x06318040–0x0631804C | 12 | libObj.so | 0x618040 |
| mods/MenuA7C2_sfx4.mod | 7 | 0x0631814C–0x06318158 | 12 | libObj.so | 0x61814C |
| mods/MenuA7C2_sfx4.mod | 8 | 0x06318208–0x06318214 | 12 | libObj.so | 0x618208 |
| mods/MenuSwitch.mod | — | 无声明 | 0 | — | — |
| mods/MenuTouchFull.mod | — | 无声明 | 0 | — | — |
| mods/OpenGate32.mod | — | 无声明 | 0 | — | — |
| mods/PlaybackFocus.mod | 1 | 0x04B10088–0x04B10094 | 12 | libInfraFsys.so | 0x19088 |
| mods/PlaybackFocus.mod | 2 | 0x06A4A4B4–0x06A4A4BC | 8 | libObj.so | 0x6184B4 |
| mods/PlaybackFocus.mod | 3 | 0x04B1557C–0x04B15588 | 12 | libInfraFsys.so | 0x1E57C |
| mods/RearLcd60fps.mod | — | 无声明 | 0 | — | — |
| mods/ScreenCal.mod | 1 | 0x065A18B2–0x065A18BC | 10 | libObj.so | 0x8A18B2 |
| mods/SfxCore.mod | — | 无声明 | 0 | — | — |
| mods/Shortcut.mod | — | 无声明 | 0 | — | — |
| mods/ShutterSound.mod | — | 无声明 | 0 | — | — |
| mods/SoftFormat.mod | — | 无声明 | 0 | — | — |
| mods/SoundList.mod | — | 无声明 | 0 | — | — |
