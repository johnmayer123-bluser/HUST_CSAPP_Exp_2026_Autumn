    .text
    .globl  cal_ave


cal_ave:
    xorl    %eax, %eax       
    movl    $10000000, %edx      
.Lloop:
    addl    (%rcx), %eax      
    addq    $4, %rcx          
    decl    %edx             
    jne     .Lloop            
    movl    $10000000, %ecx      
    cltd                     
    idivl   %ecx              
    ret