#   short cal_ave(short *scores)
#   {
#       short ave = 0;
#       for (int i = 0; i < 8; i++)
#           ave += scores[i];
#       return ave / 8;
#   }
#   %rcx = scores
#   %eax = ave
#   %edx = 循环倒计数器

    .text
    .global cal_ave

cal_ave:
    xorl %eax,%eax        # ave = 0，把累加寄存器清零
    movl $8,%edx          # 循环次数 8 装入 edx（对应 i < 8）

.Lloop:                         
    movzwl (%rcx), %r8d                      
    addl %r8d, %eax       
    addq $2, %rcx         
    decl %edx            
    jne .Lloop           
    sarl $3,%eax          
    ret               
