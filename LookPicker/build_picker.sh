set -eu
cd "$(dirname "$0")"
llvm=${LLVM_BIN:-}
if [ -n "$llvm" ]; then PATH="$llvm:$PATH"; fi
"${CLANG:-clang}" -target armv7-none-eabi -mcpu=cortex-a5 -mthumb -mfpu=vfpv3-d16 -mfloat-abi=softfp -fno-jump-tables -mno-movt -Os -ffreestanding -nostdlib -fomit-frame-pointer -fpie -Werror -Wall -c picker.c -o draw.o
"${CLANG:-clang}" -target armv7-none-eabi -c picker.s -o core.o
ld.lld -T picker.ld draw.o core.o -o picker.elf
llvm-objcopy -O binary picker.elf picker.raw
llvm-nm -n picker.elf >picker.sym
