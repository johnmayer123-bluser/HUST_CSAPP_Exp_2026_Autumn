    .text
    .globl  cal_ave
    .globl  cal_ave_unroll8



cal_ave:
    pxor    %xmm0, %xmm0        # xmm0 = [0,0,0,0]，4 个 32 位 lane 并行累加
    movl    $2500000, %edx      # 循环次数 = 10000000 / 4
.Lsimd_loop:
    paddd   (%rcx), %xmm0       # 一次读 16 字节，并行加 4 个 int
    addq    $16, %rcx           # 指针前进 4 个 int（16 字节）
    decl    %edx
    jne     .Lsimd_loop

    # 水平归约：把 xmm0 的 4 个 lane 求和成一个标量
    movdqa  %xmm0, %xmm1
    psrldq  $8, %xmm1           # 右移 8 字节（2 个 lane）
    paddd   %xmm1, %xmm0
    movdqa  %xmm0, %xmm1
    psrldq  $4, %xmm1           # 右移 4 字节（1 个 lane）
    paddd   %xmm1, %xmm0
    movd    %xmm0, %eax         # 总和 → eax

    movl    $10000000, %ecx     # 除数 N
    cltd                        # eax 符号扩展为 edx:eax
    idivl   %ecx                # eax = 总和 / N
    ret
