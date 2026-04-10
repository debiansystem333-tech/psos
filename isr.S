.globl isr_page_fault
.globl isr_double_fault
.globl isr_protection_fault

isr_page_fault:
  cli
  pusha
  mov 0x20(%esp), %eax      # error code pushed by CPU before pusha (8 regs × 4 = 32 bytes)
  push %eax
  call page_fault_handler_c
  add $4, %esp
  popa
  add $4, %esp              # pop CPU-pushed error code
  iret

isr_double_fault:
  cli
  pusha
  mov 0x20(%esp), %eax
  push %eax
  call double_fault_handler_c
  add $4, %esp
  popa
  add $4, %esp
  iret

isr_protection_fault:
  cli
  pusha
  mov 0x20(%esp), %eax
  push %eax
  call double_fault_handler_c
  add $4, %esp
  popa
  add $4, %esp
  iret
