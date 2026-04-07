#include "paging.h"
#include "idt.h"
void kmain() {
  unsigned char *vga = (unsigned char *)0xb8000;
  idt_init();
  paging_init();
  volatile uint32_t *ptr = (uint32_t*)0x1000;
  *ptr = 0x123;
  uint32_t val = *ptr;
  (void)val;
  vga[0] = 'A';
  vga[1] = 0x17;
  volatile uint32_t *bad = (uint32_t*)0x400000; // 4MB
  val = *bad;
  for (;;)
    __asm__ ("cli\n\thlt");
}
