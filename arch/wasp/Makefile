# SPDX-License-Identifier: GPL-2.0-only
KBUILD_CFLAGS += -D__DISABLE_EXPORTS
KBUILD_AFLAGS += -D__DISABLE_EXPORTS

KBUILD_CFLAGS += -include $(srctree)/arch/wasp/include/asm/wasm_compat.h -gdwarf-2
KBUILD_LDFLAGS += --import-memory

KBUILD_DEFCONFIG := wasp_defconfig

CLANG_TARGET_FLAGS := wasm32

libs-y := arch/wasp/lib/ $(libs-y)
