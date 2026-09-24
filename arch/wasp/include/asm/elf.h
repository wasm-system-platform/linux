// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_ELF_H
#define _ASM_WASP_ELF_H

#define ELF_ARCH EM_NONE
#define ELF_CLASS ELFCLASSNONE
#define ELF_PLATFORM (NULL)
#define ELF_EXEC_PAGESIZE 0
#define ELF_HWCAP 0
#define ELF_ET_DYN_BASE 0
#define ELF_DATA ELFDATANONE

typedef struct {
} elf_gregset_t;
typedef struct {
} elf_fpregset_t;

#define elf_check_arch(x) false

#endif /* _ASM_WASP_ELF_H */
