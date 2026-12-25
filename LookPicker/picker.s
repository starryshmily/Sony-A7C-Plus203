.syntax unified
.thumb
.section .original,"ax"
.global core
core:
.incbin "stable.bin",0,0xb94
@ Never restart the live catalog as a cold upload after a failed verify.
b.w verify_result
verified:
.incbin "stable.bin",0xb98,0xbe6-0xb98
swap_return:
.incbin "stable.bin",0xbe6,0x301a-0xbe6
mov r0,r3
pop.w {r4,r5,r6,lr}
b.w render
.incbin "stable.bin",0x3024,0x327c-0x3024
bl opened
.incbin "stable.bin",12928,360
bl savebank
.incbin "stable.bin",13292,344
bl savebank
.incbin "stable.bin",13640,1456
bl swaprecord
.incbin "stable.bin",15100,674
bl swaprecord
.incbin "stable.bin",15778,0x4ba2-15778
scan_return:
.incbin "stable.bin",0x4ba2,0x4bb4-0x4ba2
@ No direct block-device access if the camera filesystem is unavailable.
b.n scan_return
.incbin "stable.bin",0x4bb6,20400-0x4bb6
bl savebank
.incbin "stable.bin",20404,916
mov r0,r3
mov r1,r6
bl keys
b.w timecheck
.incbin "stable.bin",0x5354,0x5606-0x5354
timecheck:
.incbin "stable.bin",0x5606,0x58e6-0x5606
bl extra_slide
.incbin "stable.bin",0x58ea,0x5b34-0x58ea
finish:
.incbin "stable.bin",0x5b34,0x5e5c-0x5b34
mov r2,r1
mov r1,r5
mov r0,r4
bl finger
b.w finish
.incbin "stable.bin",0x5e6a,0x61f8-0x5e6a
mov r0,r4
bl release_touch
b.w finish
.incbin "stable.bin",0x6202,0x63dc-0x6202
bl cleanup
.incbin "stable.bin",0x63e0,0x6f66-0x63e0
b.w rear_wheel
resume_event:
.incbin "stable.bin",0x6f6a,0x7bf0-0x6f6a
.rept 3
.word 0x02066025
.endr
.rept 13
.word 0x02066026
.endr
.word 0x02066025,0x02066025
.incbin "stable.bin",0x7bf0+72

.text
.thumb_func
verify_result:
cbnz r0,verify_failed
ldr r1,[r3,#0x78]
b.w verified
verify_failed:
b.w swap_return
.thumb_func
cleanup:
push {r4,lr}
bl disposeextra
pop.w {r4,lr}
adds r5,#0x38
movs r6,#0x15
bx lr

.balign 4
.global native_pos
.hidden native_pos
native_pos:
.word 0x05e23c99
.global sony
.hidden sony
sony:
.word 0x05e34e0d,0x05e350f7,0x05e34dc5,0x05e34d3f,0x05e350af,0x05e34a11

.text
.thumb_func
rear_wheel:
@ Translate only the local dispatch value. Leave the Sony event intact.
ldr.w r5,[r8,#4]
ldr r2,[r3,#0x1c]
cbz r2,done
ldr r2,=0x1507004a
cmp r5,r2
beq clockwise
adds r2,#1
cmp r5,r2
bne done
ldr r5,=0x150100a2
b done
clockwise:
ldr r5,=0x15010092
done:
b.w resume_event
.ltorg
.section .rodata
@ Preserve the tested offsets of the aligned clip functions.
.space 36
.balign 4
.global clip_parent
.hidden clip_parent
clip_parent:
.word 0x6313a77,0x6313eff
