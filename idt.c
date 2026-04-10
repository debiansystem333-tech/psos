#include "idt.h"
struct idt_entry  idt[IDT_ENTRIES];
struct idt_ptr    idtp;

// extern void isr_page_fault(void);
void set_idt_entry(int vector, uint32_t handler, uint16_t selector, uint8_t type) {
  idt[vector].offset_low = handler & 0xFFFF;
  idt[vector].selector   = selector;               // code segment
  idt[vector].zero       = 0x0;
  idt[vector].type_attr  = type;
  idt[vector].offset_high= (handler >> 16) & 0xFFFF;
}
/*
void page_fault_handler_c(uint32_t error_code) {
  
  uint32_t faddr;
  __asm__ volatile("mov %%cr2, %0":"=r"(faddr));
  uint32_t pd_index = (faddr >> 22);
  uint32_t pt_index = (faddr >> 12) & 0x3FF;
  if (!(page_dir[pd_index] & PAGE_PRESENT)) {
    uint32_t *new_table = (uint32_t*)alloc_page();
    for (int i = 0; i < 1024; i++) new_table[i] = 0x0;
    page_dir[pd_index] = ((uint32_t)new_table) | PAGE_PRESENT | PAGE_RW;
    // __asm__ volatile ("invlpg (%0)"::"r"(faddr));
  }
  
  uint32_t *page_table = (uint32_t*)(page_dir[pd_index] & 0xFFFFF000);
  if (!(page_table[pt_index] & PAGE_PRESENT)) {
    uint32_t *frame = alloc_page();
    page_table[pt_index] = ((uint32_t)frame) | PAGE_PRESENT | PAGE_RW;
    __asm__ volatile ("invlpg (%0)"::"r"(faddr));
  }
  puts("page fault handled successfullly");
  // __asm__ volatile ("cli;hlt");
}
void double_fault_handler_c(uint32_t error_code) {
  (void)error_code;
  puts("DOUBLE FAULT");
  __asm__ volatile("hlt");
}
void protection_fault_handler_c(uint32_t error_code) {
  (void)error_code;
  puts("PROTECTION FAULT");
  __asm__ volatile("hlt");
}
*/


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
  set_idt_entry(0x08, (uint32_t)isr_double_fault, 0x08, 0x8E);
  set_idt_entry(0x0D, (uint32_t)isr_protection_fault, 0x08, 0x8E);
  set_idt_entry(0x0E, (uint32_t)isr_page_fault, 0x08, 0x8E);
  __asm__ volatile ("lidt %0"::"m"(idtp));
}
