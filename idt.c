#include "idt.h"

struct idt_entry  idt[IDT_ENTRIES];
struct idt_ptr    idtp;

// extern void isr_page_fault(void);
void set_idt_entry(int n, uint32_t handler) {
  idt[n].offset_low = handler & 0xFFFF;
  idt[n].selector   = 0x08;               // code segment
  idt[n].zero       = 0x00;
  idt[n].type_attr  = 0x8E;
  idt[n].offset_high= (handler >> 16) & 0xFFFF;
}

void page_fault_handler_c(uint32_t error_code) {
  (void)error_code;
  uint16_t *vga = (uint16_t*)0xb8000;
  vga[0] = 'P' | 0x4F00;
  vga[1] = 'F' | 0x4F00;
  while(1)
    __asm__ volatile("cli\n\t hlt");
}





void idt_init(void) {
  idtp.limit  = sizeof(idt) - 1;
  idtp.base   = (uint32_t)&idt;
  for (uint32_t i = 0; i < IDT_ENTRIES; i++) {
    idt[i].offset_low = 0;
    idt[i].selector   = 0;
    idt[i].zero       = 0;
    idt[i].type_attr  = 0;
    idt[i].offset_high= 0;
  }
  set_idt_entry(14, (uint32_t)isr_page_fault);
  __asm__ volatile ("lidt %0"::"m"(idtp));
}
