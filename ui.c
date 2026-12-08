#include <stdio.h>
#include <string.h>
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

int ui_read_word(const char *prompt, char *out, int size)
{
    char line[256];

    while (1) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return -1;
        }

        if (strchr(line, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            printf("Ошибка: слишком длинный ввод\n");
            continue;
        }

        line[strcspn(line, "\n")] = '\0';

        if (line[0] == '\0') {
            printf("Ошибка: пустой ввод\n");
        } else if (strchr(line, ' ') != NULL) {
            printf("Ошибка: пробелы использовать нельзя\n");
        } else if ((int)strlen(line) >= size) {
            printf("Ошибка: максимум %d символов\n", size - 1);
        } else {
            strcpy(out, line);
            return 0;
        }
    }
}

/* Сколько символов в строке (а не байт). Кириллица в UTF-8 занимает 2 байта. */
static int utf8_len(const char *s)
{
    int n = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (((unsigned char)s[i] & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

/* Печатает строку и добивает пробелами до ширины width. */
static void print_padded(const char *s, int width)
{
    printf("%s", s);
    for (int i = utf8_len(s); i < width; i++) {
        printf(" ");
    }
}
//Эта функция печатает заголовок таблицы с тремя столбцами: "сервис", "логин" и "пароль".
static void print_header(void)
{
    print_padded("сервис", 16);
    print_padded("логин", 16);
    printf("пароль\n");
}
// Эта функция печатает одну строку таблицы с данными из структуры Record. Она использует функцию print_padded для выравнивания столбцов и заменяет пароль на звездочки.
static void print_row(const Record *r)
{
    print_padded(r->service, 16);
    print_padded(r->login, 16);
    printf("********\n");
}
// Эта функция печатает таблицу с записями. Если записей нет, она выводит сообщение "(записей нет)". В противном случае она вызывает функции print_header и print_row для отображения заголовка и каждой записи.
void ui_print_table(const Record records[], int count)
{
    if (count == 0) {
        printf("(записей нет)\n");
        return;
    }

    print_header();
    for (int i = 0; i < count; i++) {
        print_row(&records[i]);
    }
}

int ui_find(const Record records[], int count, const char *query)
{
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(records[i].service, query) != NULL) {
            if (found == 0) {
                print_header();
            }
            print_row(&records[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("Ничего не найдено.\n");
    }
    return found;
}