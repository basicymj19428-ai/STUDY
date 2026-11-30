#include <stdio.h>

int main(void)
{
    int a, b;
    int min;
    
    scanf("%d %d", &a, &b);

    min = a - b;

    printf("%d", min);

    return 0;
}