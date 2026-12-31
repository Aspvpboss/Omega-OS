#include "elf-loader.h"
#include <string.h>

#define EI_NIDENT       16
#define SHT_REL         9
#define R_ARM_NONE      0
#define R_ARM_RELATIVE  23
#define ELF32_R_TYPE(i) ((u8)(i))

typedef u16 Elf32_Half;
typedef u32 Elf32_Word;
typedef i32 Elf32_Sword;
typedef u32 Elf32_Addr;
typedef u32 Elf32_Off;

typedef struct {
    u8          e_ident[EI_NIDENT];
    Elf32_Half  e_type;
    Elf32_Half  e_machine;
    Elf32_Word  e_version;
    Elf32_Addr  e_entry;
    Elf32_Off   e_phoff;
    Elf32_Off   e_shoff;
    Elf32_Word  e_flags;
    Elf32_Half  e_ehsize;
    Elf32_Half  e_phentsize;
    Elf32_Half  e_phnum;
    Elf32_Half  e_shentsize;
    Elf32_Half  e_shnum;
    Elf32_Half  e_shstrndx;
} Elf32_Ehdr;

typedef struct {
    Elf32_Word  p_type;
    Elf32_Off   p_offset;
    Elf32_Addr  p_vaddr;
    Elf32_Addr  p_paddr;
    Elf32_Word  p_filesz;
    Elf32_Word  p_memsz;
    Elf32_Word  p_flags;
    Elf32_Word  p_align;
} Elf32_Phdr;

typedef struct {
    Elf32_Word  sh_name;
    Elf32_Word  sh_type;
    Elf32_Word  sh_flags;
    Elf32_Addr  sh_addr;
    Elf32_Off   sh_offset;
    Elf32_Word  sh_size;
    Elf32_Word  sh_link;
    Elf32_Word  sh_info;
    Elf32_Word  sh_addralign;
    Elf32_Word  sh_entsize;
} Elf32_Shdr;

typedef struct {
    Elf32_Addr  r_offset;
    Elf32_Word  r_info;
} Elf32_Rel;

PUBLIC u32 parse_elf_into_exe(const u8 *elf_file, u32 file_size, elf_executable_t *elf_exe) {
    if (file_size < sizeof(Elf32_Ehdr)) return 1;
    const Elf32_Ehdr *ehdr = (const Elf32_Ehdr *)elf_file;

    if (ehdr->e_ident[0] != 0x7F || ehdr->e_ident[1] != 'E' ||
        ehdr->e_ident[2] != 'L'  || ehdr->e_ident[3] != 'F') return 1;

    if (ehdr->e_phnum != 1) return 1;
    if (ehdr->e_phoff + sizeof(Elf32_Phdr) > file_size) return 1;

    const Elf32_Phdr *phdr = (const Elf32_Phdr *)(elf_file + ehdr->e_phoff);
    if (phdr->p_filesz > phdr->p_memsz) return 1;
    if (phdr->p_offset + phdr->p_filesz > file_size) return 1;

    elf_exe->elf_file = elf_file;
    elf_exe->file_size = file_size;
    elf_exe->src = elf_file + phdr->p_offset;
    elf_exe->filesz = phdr->p_filesz;
    elf_exe->memsz = phdr->p_memsz;
    elf_exe->vaddr = phdr->p_vaddr;
    elf_exe->entry_offset = ehdr->e_entry - phdr->p_vaddr;

    return 0;
}

PRIVATE u32 apply_relocations(const elf_executable_t *elf_exe, u8 *base) {
    const Elf32_Ehdr *ehdr = (const Elf32_Ehdr *)elf_exe->elf_file;
    if (!ehdr->e_shoff || !ehdr->e_shnum) return 0;

    if (ehdr->e_shentsize != sizeof(Elf32_Shdr)) return 1;
    if (ehdr->e_shoff + (u32)ehdr->e_shnum * sizeof(Elf32_Shdr) > elf_exe->file_size) return 1;

    const Elf32_Shdr *shdrs = (const Elf32_Shdr *)(elf_exe->elf_file + ehdr->e_shoff);
    u32 delta = (u32)(uintptr_t)base - elf_exe->vaddr;

    for (u32 i = 0; i < ehdr->e_shnum; i++) {
        if (shdrs[i].sh_type != SHT_REL) continue;
        if (shdrs[i].sh_offset + shdrs[i].sh_size > elf_exe->file_size) return 1;

        const Elf32_Rel *rels = (const Elf32_Rel *)(elf_exe->elf_file + shdrs[i].sh_offset);
        u32 count = shdrs[i].sh_size / sizeof(Elf32_Rel);

        for (u32 j = 0; j < count; j++) {
            u8 type = ELF32_R_TYPE(rels[j].r_info);
            if (type == R_ARM_NONE) continue;
            if (type != R_ARM_RELATIVE) return 1;

            if (rels[j].r_offset < elf_exe->vaddr) return 1;
            u32 off = rels[j].r_offset - elf_exe->vaddr;
            if (off + sizeof(u32) > elf_exe->memsz) return 1;

            u32 val;
            memcpy(&val, base + off, sizeof(u32));
            val += delta;
            memcpy(base + off, &val, sizeof(u32));
        }
    }

    return 0;
}

PUBLIC u32 load_elf_into_memory(const elf_executable_t *elf_exe, void *dest) {
    u8 *base = (u8 *)dest;
    memcpy(base, elf_exe->src, elf_exe->filesz);
    if (elf_exe->memsz > elf_exe->filesz) {
        memset(base + elf_exe->filesz, 0, elf_exe->memsz - elf_exe->filesz);
    }
    return apply_relocations(elf_exe, base);
}


