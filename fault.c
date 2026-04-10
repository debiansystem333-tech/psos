#include "fault.h"
#include "paging.h"
#include "com1.h"
#include "idt.h"
#include "pmm.h"


void page_fault_handler_c(uint32_t error_code) {
  uint32_t faddr;
  __asm__ volatile ("mov %%cr2, %0":"=r"(faddr));
  page_dir_entry_t pd_index   = (faddr >> 22);
  page_table_entry_t pt_index = (faddr >> 12) & 0x3FF;
  
  if (!(page_dir[pd_index] & PAGE_PRESENT)) {
    uint32_t *new_page = (uint32_t*)alloc_page();
    for (int i = 0; i < 1024; i++) new_page[i] = 0;
    page_dir[pd_index] = ((uint32_t)new_page) | PAGE_PRESENT | PAGE_RW;
  }
  
  uint32_t *page_table = (uint32_t*)(page_dir[pd_index] & 0xFFFFF000);
  if (!(page_table[pt_index] & PAGE_PRESENT)) {
    uint32_t *frame = (uint32_t*)alloc_page();
    page_table[pt_index] = ((uint32_t)frame) | PAGE_PRESENT | PAGE_RW;
    __asm__ volatile ("invlpg (%0)"::"r"(faddr));
  }
  puts("page fault handled");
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