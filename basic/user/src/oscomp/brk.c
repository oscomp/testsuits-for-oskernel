#include "stdio.h"
#include "unistd.h"

/* 本测例的 printf 只支持 32 位十进制整数。按指针位宽转换后输出完整地址。 */
static void print_break(const char *label, uintptr_t value)
{
    char digits[3 * sizeof(value) + 1];
    char *end = digits + sizeof(digits);
    *--end = '\0';
    do {
        *--end = '0' + value % 10;
        value /= 10;
    } while (value);
    printf("%s%s\n", label, end);
}

static int test_brk(void)
{
    const char *labels[] = {"After alloc,heap pos: ", "Alloc again,heap pos: "};
    TEST_START(__func__);
    uintptr_t current = (uintptr_t)brk(0);
    print_break("Before alloc,heap pos: ", current);
    int ok = current != 0;
    for (int i = 0; i < 2; ++i) {
        uintptr_t requested = current + 64;
        uintptr_t returned = (uintptr_t)brk((void *)requested);
        uintptr_t observed = (uintptr_t)brk(0);
        print_break(labels[i], observed);
        if (requested <= current || returned != requested || observed != requested)
            ok = 0;
        current = observed;
    }
    TEST_END(__func__);
    return ok ? 0 : 1;
}

int main(void)
{
    return test_brk();
}
