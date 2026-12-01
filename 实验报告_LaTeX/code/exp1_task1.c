#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct student
{
    char name[10];
    short age;
    float score;
    char remark[200];
} student;

#define N 5
#define N1 2
#define N2 3

student before_compress[N];
student decompress[N];

char message[N * (sizeof(short) + sizeof(char) * 10 + sizeof(float) + sizeof(char) * 200)];

int pack_student_bytebybyte(student *s, int sno, char *buf)
{
    int i, j;
    int pos = 0;
    unsigned char *p;
    for (i = 0; i < sno; i++)
    {
        // 写name,包含结尾的空字符
        for (j = 0; j < 10; j++)
        {
            buf[pos++] = s[i].name[j];
            if (s[i].name[j] == '\0')
                break;
        }
        // 写age
        p = (unsigned char *)&s[i].age;
        for (j = 0; j < (int)sizeof(short); j++)
            buf[pos++] = (char)p[j];
        // 写score
        p = (unsigned char *)&s[i].score;
        for (j = 0; j < (int)sizeof(float); j++)
            buf[pos++] = (char)p[j];
        // 写remark;
        for (j = 0; j < 200; j++)
        {
            buf[pos++] = s[i].remark[j];
            if (s[i].remark[j] == '\0')
                break;
        }
    }
    return pos;
}

int pack_student_whole(student *s, int sno, char *buf)
{
    int i;
    char *p = buf;
    for (i = 0; i < sno; i++)
    {
        strcpy(p, s[i].name);
        p += (strlen(s[i].name) + 1);

        memcpy(p, &s[i].age, sizeof(short));
        p += sizeof(short);

        memcpy(p, &s[i].score, sizeof(float));
        p += sizeof(float);

        strcpy(p, s[i].remark);
        p += (strlen(s[i].remark) + 1);
    }
    return (int)(p - buf);
}

int restore_student(char *buf, int len, student *s)
{
    int pos = 0, count = 0, str_len;
    while (pos < len)
    {
        str_len = (int)strlen(buf + pos);
        if (str_len >= (int)sizeof(s[count].name))
            return count;
        strcpy(s[count].name, buf + pos);
        pos += str_len + 1;
        if (pos + (int)sizeof(short) + (int)sizeof(float) > len)
            return count;

        memcpy(&s[count].age, buf + pos, sizeof(s[count].age));
        pos += sizeof(s[count].age);
        memcpy(&s[count].score, buf + pos, sizeof(s[count].score));
        pos += sizeof(s[count].score);
        if (pos >= len)
            return count;
        str_len = (int)strlen(buf + pos);
        if (str_len >= (int)sizeof(s[count].remark))
            return count;
        strcpy(s[count].remark, buf + pos);
        pos += str_len + 1;
        ++count;
    }
    return count;
}

void trans2bits(unsigned int num)
{
    int cnt = 0;
    int arr[25];
    while (num)
    {
        arr[cnt++] = num & 1U;
        num >>= 1;
    }
    for (int i = cnt - 1; i >= 0; i--)
        printf("%u", arr[i]);
    printf("\n");
}

int main()
{
    before_compress[0] = (student){"studente", 19, 81., "example"};
    before_compress[1] = (student){"Robin", 20, 82., "Hendrix's fan"};
    before_compress[2] = (student){"Alice", 21, 83., "Taylor Swift's fan"};
    before_compress[3] = (student){"Blake", 22, 84., "Justin Bieber's fan"};
    before_compress[4] = (student){"James", 23, 85., "Lebang Zhanshi's fan"};
    int len1 = pack_student_bytebybyte(before_compress, N1, message);
    int len2 = pack_student_whole(before_compress + N1, N2, message + len1);
    int total = len1 + len2;
    //-exec x/40bx message
    printf("压缩前数据长度：%zu 字节\n",
           sizeof(before_compress));
    printf("压缩后数据长度：%d 字节\n",
           total);
    // 以十六进制的形式输出message前40个字节的内容
    printf("message数组的首地址为: %p\n", (void *)message);
    printf("message的前40个字节：\n");
    for (int i = 0; i < 40; i++)
    {
        printf("%02X ", (unsigned int)(unsigned char)message[i]);
        if ((i + 1) % 8 == 0)
            printf("\n");
    }
    // 打印解压缩前的数组
    for (int i = 0; i < N; i++)
    {
        printf("第%d个学生的信息为：\n", i + 1);
        printf("姓名：%s 年龄：%hd 成绩：%f 备注：%s\n", before_compress[i].name, before_compress[i].age, before_compress[i].score, before_compress[i].remark);
    }
    // 解压缩和解压缩后的数组打印
    restore_student(message, total, decompress);
    for (int i = 0; i < N; i++)
    {
        printf("第%d个学生的信息为：\n", i + 1);
        printf("姓名：%s 年龄：%hd 成绩：%f 备注：%s\n", decompress[i].name, decompress[i].age, decompress[i].score, decompress[i].remark);
    }
    // 浮点数拆解
    unsigned char *p = (unsigned char *)&(before_compress[0].score);
    for (int i = 0; i < sizeof(float); i++)
        printf("%x ", (unsigned char)*(p + i));
    unsigned int bits;
    unsigned int sign;
    unsigned int exp;
    unsigned int fraction;
    memcpy(&bits, &before_compress[0].score, sizeof(unsigned int));
    sign = (unsigned int)((bits >> 31) & 1U);
    exp = (unsigned int)((bits >> 23) & 0xFFU);
    fraction = (unsigned int)(bits & 0x7FFFFFU);
    printf("第0个学生的学习成绩：%.2f\n", before_compress[0].score);
    printf("该浮点数的符号位为%u\n", sign);
    printf("该浮点数的指数部分是：");
    trans2bits(exp);
    printf("该浮点数的尾数部分是：");
    trans2bits(fraction);
}