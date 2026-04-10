#include "paging.h"
#include "idt.h"
#include "pmm.h"
void kmain() {
  unsigned char *vga = (unsigned char *)0xb8000;
  idt_init();
  paging_init();
  uint32_t *ptr;
  base = 0x3FF000;
  uint32_t fix = 0x800000;
  for (int i =0; i < 10; i++) {
    ptr = (uint32_t*)fix;
    *ptr = 1;
    fix += 0x1000;
  }
  base = 0x400000;
  
  
  
  // uint32_t va = 0x3ff000;
  // uint32_t pd = (va >> 22);
  // uint32_t pt = (va >> 12) & 0x3FF;
  // uint32_t *page_table = (uint32_t*)(page_dir[pd] & 0xFFFFF000);
  // page_table[pt] &= ~(PAGE_RW);
  // __asm__ volatile ("invlpg (%0)"::"r"(va));
  for (;;)
    __asm__ ("cli\n\thlt");
}
