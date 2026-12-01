#include <iostream>
using namespace std;

int absVal(int x)
{
    int base = 1 << (8 * sizeof(int) - 1);
    if (!(base & 1))
        return x;
    int temp = x + (~0);
    return ~temp;
}

int negative(int x)
{
    int base = 1 << (8 * sizeof(int) - 1);
    if (base & 1)
        return ~(x + (~0));
    return (~x) + 1;
}

int bitAnd(int x, int y)
{
    return ~((~x) | (~y));
}

int bitOr(int x, int y)
{
    return ~((~x) & (~y));
}

int bitXor(int x, int y)
{
    return (~(x & y)) & (~((~x) & (~y)));
}

int isTmax(int x)
{
    int Tmax = (~0) ^ (1 << (8 * sizeof(int) - 1));
    if (!(x ^ Tmax))
        return 1;
    return 0;
}

int bitCount(int x)
{
    x = (unsigned int)x;
    int cnt = 0;
    while (x)
    {
        if (x & 1)
            cnt++;
        x >>= 1;
    }
    return cnt;
}

int bitMask(int highbit, int lowbit)
{
    unsigned int base = 1 << (highbit + 1);
    base = base + (~0);
    return (base >> lowbit) << lowbit;
}

int addOK(int x, int y)
{
    int res = x + y;
    int sign = 1 << (8 * sizeof(int) - 1);
    if ((sign & res) && (!(sign & x)) && !((sign & y)))
        return 0;
    if ((!(sign & res)) && (sign & x) && (sign & y))
        return 0;
    return 1;
}

int byteSwap(int x, int n, int m)
{
    // 要求n<m
    int sign = 0xff; // 00000000 00000000 00000000 11111111
    int byte_m = sign & (x >> 8 * m);
    int byte_n = sign & (x >> 8 * n);
    x = x & (~(0xff << 8 * n));
    x = x & (~(0xff << 8 * m));
    x = x | (byte_m << n * 8);
    x = x | (byte_n << m * 8);
    return x;
}

int bang(int x)
{
    int sign = 1 << (8 * sizeof(int) - 1);
    int negative_x = negative(x); // 调用上面已经完成的函数
    if (!(negative_x & sign) && !(x & sign))
        return 0;
    return 1;
}

int bitParity(int x)
{
    // 等效于有奇数个二进制1，返回1；否则返回0
    int bits = sizeof(int) * 8;
    int cnt = 0, cnt_1_equal = 0;
    while (cnt < 16)
    {
        if (((x >> cnt) & 1) && ((x >> (cnt + 16)) & 1))
        {
            cnt++;
            continue;
        }
        else if ((!((x >> cnt) & 1)) && (!((x >> (cnt + 16)) & 1)))
        {
            cnt++;
            continue;
        }
        cnt_1_equal++;
        cnt++;
    }
    if (cnt_1_equal & 1)
        return 1;
    return 0;
}

int main()
{
    cout << absVal(0) << " " << absVal(100) << " " << abs(-100) << endl;
    cout << negative(0) << " " << negative(100) << " " << negative(-100) << endl;
    cout << (bitAnd(1, -1) == (1 & -1)) << endl;
    cout << (bitOr(1, -1) == (1 | -1)) << endl;
    cout << (bitXor(1, -1) == (-1 ^ 1)) << endl;
    cout << isTmax(0x7fffffff) << " " << isTmax(114514) << endl;
    cout << bitCount(0x7fffffff) << endl;
    printf("%#x\n", bitMask(5, 3));
    cout << addOK(114514, 713121) << " " << addOK(0x7fffffff, 1) << addOK(0xffffffff, -1) << endl;
    printf("%#x %#x\n", byteSwap(0x12345678, 1, 3), byteSwap(0xdeadbeef, 0, 2));
    cout << bang(0) << " " << bang(1) << " " << bang(-1) << endl;
    cout << bitParity(5) << " " << bitParity(7);
    return 0;
}