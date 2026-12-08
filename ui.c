#include <stdio.h>
#include "ui.h"

void ui_print_menu(void)
{
    printf("\n=== Менеджер паролей ===\n");
    printf("1. Показать все записи\n");
    printf("2. Добавить запись\n");
    printf("3. Найти по сервису\n");
    printf("4. Сгенерировать пароль\n");
    printf("0. Выход\n");
}

int ui_read_int(const char *prompt, int min, int max)
{
    char line[64];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;
        }

        if (sscanf(line, "%d %c", &value, &extra) == 1
            && value >= min && value <= max) {
            return value;
        }

        printf("Ошибка: введите целое число от %d до %d\n", min, max);
    }
}