ENTRY(render)
SECTIONS {
 . = 0;
 .ui : { *(.text*) *(.rodata*) }
 .lpversion 0x4fc0 : { KEEP(*(.lpversion)) }
 . = 0x5000;
 .original : { *(.original) }
 /DISCARD/ : { *(.ARM.exidx*) *(.comment*) *(.note*) }
}
panel = core + 0x565;
style = core + 0x61d;
label = core + 0x651;
draw = core + 0x2fdd;
show = core + 0x30d9;
choose = core + 0x3399;
adjust = core + 0x35f9;
tune = core + 0x3405;
scan = core + 0x4b5d;
loadpack = core + 0x3ad5;
action = core + 0x4df1;
positions = core + 0x7dd;
stocksave = core + 0x1fb5;
swapstock = core + 0xb75;
