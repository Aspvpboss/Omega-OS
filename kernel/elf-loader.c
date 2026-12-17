#include "elf-loader.h"
#include "kernel_stdio.h"

#define EI_NIDENT (16)

typedef u16 Elf32_Half;
typedef u32 Elf32_Word;
typedef i32 Elf32_Sword;
typedef u32 Elf32_Addr;
typedef u32 Elf32_Off;

typedef struct {
    
    u8          e_ident[EI_NIDENT]; /* Magic number and other info */
    Elf32_Half  e_type;             /* Object file type */
    Elf32_Half  e_machine;          /* Architecture */
    Elf32_Word  e_version;          /* Object file version */
    Elf32_Addr  e_entry;            /* Entry point virtual address */
    Elf32_Off   e_phoff;            /* Program header table file offset */
    Elf32_Off   e_shoff;            /* Section header table file offset */
    Elf32_Word  e_flags;            /* Processor-specific flags */
    Elf32_Half  e_ehsize;           /* ELF header size in bytes */
    Elf32_Half  e_phentsize;        /* Program header table entry size */
    Elf32_Half  e_phnum;            /* Program header table entry count */
    Elf32_Half  e_shentsize;        /* Section header table entry size */
    Elf32_Half  e_shnum;            /* Section header table entry count */
    Elf32_Half  e_shstrndx;         /* Section header string table index */

} Elf32_Ehdr;

typedef struct {

    Elf32_Word	p_type;			/* Segment type */
    Elf32_Off	p_offset;		    /* Segment file offset */
    Elf32_Addr	p_vaddr;		/* Segment virtual address */
    Elf32_Addr	p_paddr;		/* Segment physical address */
    Elf32_Word	p_filesz;		/* Segment size in file */
    Elf32_Word	p_memsz;		/* Segment size in memory */
    Elf32_Word	p_flags;		/* Segment flags */
    Elf32_Word	p_align;		/* Segment alignment */

} Elf32_Phdr;



u32 parse_elf_into_exe(const u8 *elf_file, u32 file_size, elf_executable_t *elf_exe) {
    
    if(file_size < sizeof(Elf32_Ehdr)) return 1;
    Elf32_Ehdr *executable_header = (Elf32_Ehdr*)elf_file;
    
    if(executable_header->e_ident[0] != 0x7F) return 1;
    if(executable_header->e_ident[1] != 'E') return 1;
    if(executable_header->e_ident[2] != 'L') return 1;
    if(executable_header->e_ident[3] != 'F') return 1;

    if(executable_header->e_phnum == 0) return 1;

    Elf32_Phdr *program_header_table = (Elf32_Phdr*)(elf_file + executable_header->e_phoff);
    omega_printf("%d ", executable_header->e_phnum); 
    for(u32 i = 0; i < executable_header->e_phnum; i += executable_header->e_phentsize){
        Elf32_Phdr *header = &program_header_table[i];
        omega_printf("- binary size: %u\n", header->p_memsz);
    }


    return 0;
}


