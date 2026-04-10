#pragma once

typedef unsigned int __base32;
#define PS                    4096
#define ALIGN_UP(addr, size)  (((addr) + (size) - 1) & ~((size) - 1))
extern __base32 base;
void *alloc_page();
void free_page();