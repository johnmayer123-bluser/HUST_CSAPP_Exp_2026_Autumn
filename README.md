# 计算机系统基础 实验（CSAPP）

指导教师：赵进

本仓库包含五个实验的源代码、任务书与最终实验报告。

## 最终交付物

| 文件 | 说明 |
| --- | --- |
| `计算机系统基础实验报告-公开版.pdf` | **最终实验报告**（五个实验合一，单一封面，35 页） |
| `实验报告_LaTeX/` | 报告的 LaTeX 源码（华中科技大学计算机学院模板） |

LaTeX 重新编译：进入 `实验报告_LaTeX/`，执行 `xelatex report.tex` 两遍（需 TeX Live，XeLaTeX 引擎）。详见该目录下 `编译说明.txt`。

## 目录结构

```
Experiment_1/   数据表示和等效运算
    TASK_1.c             数据压缩与解压
    TASK_2.cpp           位运算
    实验一-公开版.docx   实验报告（脱敏版）

Experiment_2/   汇编和 C 的混合编程及优化
    main_exp/            主实验（成绩管理：cal_ave.s 手写汇编、各版本 .s、源码）
    cal_val_large_scale_test/  大规模下 SIMD 优化对比
    sort_large_scale_test/     选择排序 vs 快速排序对比
    运行结果.md          各任务运行计时记录

Experiment_3/   机器级语言理解——二进制炸弹拆除
    bomb.c support.c support.h  驱动与辅助源码
    phases.o             各关目标文件（教师提供，不可重新生成）
    sol3.txt             六关拆弹答案（含选做 4/5/6）
    生成：gcc -g -o bomb -D U1 bomb.c support.c phases.o

Experiment_4/   机器级语言理解——缓冲区溢出攻击
    bufbomb.c buf.c verinfo.c   源码
    smoke_hex.txt fizz_hex.txt   必做两关攻击串
    bang.s boom.s bang_hex.txt boom_hex.txt  选做两关注入代码与攻击串
    实验四-公开版.docx   实验报告（脱敏版）
    生成：gcc -g -fno-stack-protector -no-pie -fcf-protection=none \
          -Wl,-z,execstack -DU1 verinfo.c bufbomb.c buf.c -o bufbomb

Experiment_5/   ELF 文件与程序链接
    main.c sub.c         源码
    main.s main.o        生成的汇编与可重定位目标文件
    链接实验_操作指导.pptx 链接实验任务_实验报告_202604.docx  任务资料
```

## 说明

- `.exe`、`bomb`、`bufbomb` 等编译产物已清理，可由上面命令按需重新生成（见 `.gitignore`）。
- 实验 3、4 的选做部分（炸弹第 4/5/6 关、缓冲区溢出 bang/boom）均已完成并在 WSL2 Ubuntu 24.04 下实际运行验证，过程与结果见最终报告。

> 公开版：已隐去姓名、学号、班级及学号派生值。报告和实验记录中的掩码、占位符不是实际运行参数。
