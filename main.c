#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "record.h"
#include "storage.h"
#include "crypto.h"
#include "generator.h"
#include "ui.h"

#define VAULT_FILE "vault.txt"

/* Шифрует пароли в копии и сохраняет. В памяти остаются открытые пароли. */
static int save_encrypted(const Record records[], int count, int shift)
{
    Record tmp[MAX_RECORDS];
    int i;

    memcpy(tmp, records, sizeof(Record) * count);
    for (i = 0; i < count; i++)
        caesar_encrypt(tmp[i].password, shift);

    return save_records(VAULT_FILE, tmp, count);
}

static void add_record(Record records[], int *count, int shift)
{
    Record r;
    int mode;

    if (*count >= MAX_RECORDS) {
        printf("Хранилище заполнено (%d записей).\n", MAX_RECORDS);
        return;
    }

    if (ui_read_word("Сервис: ", r.service, MAX_LEN) < 0) return;
    if (ui_read_word("Логин: ", r.login, MAX_LEN) < 0) return;

    mode = ui_read_int("Пароль: 1 - ввести самому, 2 - сгенерировать: ", 1, 2);
    if (mode == 1) {
        if (ui_read_word("Пароль: ", r.password, MAX_LEN) < 0) return;
    } else {
        int len = ui_read_int("Длина пароля: ", GEN_MIN_LEN, GEN_MAX_LEN);
        generate_password(len, r.password);
        printf("Сгенерирован пароль: %s\n", r.password);
    }

    records[*count] = r;
    (*count)++;

    if (save_encrypted(records, *count, shift) != 0)
        printf("Ошибка сохранения в %s!\n", VAULT_FILE);
    else
        printf("Запись добавлена.\n");
}

static void delete_record(Record records[], int *count, int shift)
{
    int n, i;

    if (*count == 0) {
        printf("Записей нет.\n");
        return;
    }
    ui_print_table(records, *count);
    n = ui_read_int("Номер записи для удаления (0 - отмена): ", 0, *count);
    if (n == 0) return;

    for (i = n - 1; i < *count - 1; i++)
        records[i] = records[i + 1];
    (*count)--;

    if (save_encrypted(records, *count, shift) != 0)
        printf("Ошибка сохранения в %s!\n", VAULT_FILE);
    else
        printf("Запись удалена.\n");
}

/* Показывает пароль выбранной записи открытым текстом. */
static void show_password(const Record records[], int count)
{
    int n;

    if (count == 0) {
        printf("Записей нет.\n");
        return;
    }
    ui_print_table(records, count);
    n = ui_read_int("Номер записи (0 - отмена): ", 0, count);
    if (n == 0) return;

    printf("%s | %s | пароль: %s\n",
           records[n - 1].service, records[n - 1].login,
           records[n - 1].password);
}

int main(void)
{
    Record records[MAX_RECORDS];
    char master[MAX_LEN];
    int count, shift, i, choice;

    srand((unsigned)time(NULL));

    if (ui_read_word("Мастер-пароль: ", master, MAX_LEN) < 0)
        return 0;
    shift = key_from_master(master);

    count = load_records(VAULT_FILE, records, MAX_RECORDS);
    for (i = 0; i < count; i++)
        caesar_decrypt(records[i].password, shift);

    printf("Загружено записей: %d\n", count);

    for (;;) {
        printf("\n1 - показать все\n2 - добавить\n3 - найти по сервису\n"
               "4 - удалить\n5 - показать пароль\n0 - выход\n");
        choice = ui_read_int("Выбор: ", 0, 5);

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            ui_print_table(records, count);
        } else if (choice == 2) {
            add_record(records, &count, shift);
        } else if (choice == 3) {
            char query[MAX_LEN];
            if (ui_read_word("Название сервиса: ", query, MAX_LEN) < 0)
                break;
            ui_find(records, count, query);
        } else if (choice == 4) {
            delete_record(records, &count, shift);
        } else if (choice == 5) {
            show_password(records, count);
        }
    }

    if (save_encrypted(records, count, shift) != 0)
        printf("Ошибка сохранения в %s!\n", VAULT_FILE);

    return 0;
}