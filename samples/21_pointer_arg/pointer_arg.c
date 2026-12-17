#include <stdio.h>

void swap_value(int x, int y)
{
    int tmp = x;
    x = y;
    y = tmp;
    printf("swap_value:   x=%d, y=%d\n", x, y);
}

void swap_pointer(int *px, int *py)
{
    printf("swap_pointer: px=%p, py=%p\n", (void *)px, (void *)py);
    int tmp = *px;
    *px = *py;
    *py = tmp;
}

int main(void)
{
    int a = 10;
    int b = 20;
    printf("main: &a=%p, &b=%p\n", (void *)&a, (void *)&b);

    swap_value(a, b);
    printf("main: after swap_value,   a=%d, b=%d\n", a, b);

    swap_pointer(&a, &b);
    printf("main: after swap_pointer, a=%d, b=%d\n", a, b);

    return 0;
}
