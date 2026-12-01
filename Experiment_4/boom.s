.text
.globl _start
_start:
    mov    $0xXXXXXXX, %eax
    movabs $0x7fffffffe200, %rbp
    push   $0x4015c0
    ret
