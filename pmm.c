#include "pmm.h"


__base32 base = 0x300000;
void *alloc_page() {
  __base32*page = (__base32*)base;
  base += PS;
  page = (__base32*)ALIGN_UP((__base32)page, PS);
  return page;
}

void free_page() {
  // TODO
}