#include <stdio.h>
#include <string.h>
#include "ui.h"
#include "generator.h"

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

/* Рисует полоску надёжности из 10 клеток: заполненные и пустые. */
static void print_bar(int strength)
{
    int filled = strength / 10;

    for (int i = 0; i < 10; i++) {
        printf("%s", i < filled ? "█" : "░");
    }
}

/* Печатает заголовок таблицы с четырьмя столбцами: сервис, логин, пароль, надёжность. */
static void print_header(void)
{
    print_padded("сервис", 16);
    print_padded("логин", 16);
    print_padded("пароль", 12);
    printf("надежность\n");
}

/* Печатает одну строку таблицы: пароль звёздочками, рядом полоска и число. */
static void print_row(const Record *r)
{
    int strength = password_strength(r->password);

    print_padded(r->service, 16);
    print_padded(r->login, 16);
    print_padded("********", 12);
    print_bar(strength);
    printf(" %3d\n", strength);
}

/* Печатает таблицу с записями. Если записей нет, выводит "(записей нет)". */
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