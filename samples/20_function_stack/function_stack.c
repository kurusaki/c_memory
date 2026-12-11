#include <stdio.h>

int add(int a, int b)
{
    int sum = a + b;
    printf("add: a=%d, b=%d, sum=%d\n", a, b, sum);
    return sum;
}

int calculate(int x)
{
    int total = add(x, 5);
    printf("calculate: x=%d, total=%d\n", x, total);
    return total * 2;
}

int main(void)
{
    int input = 10;
    printf("main: before call, input=%d\n", input);
    int result = calculate(input);
    printf("main: after call, result=%d\n", result);
    return 0;
}
