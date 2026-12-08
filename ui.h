#ifndef UI_H
#define UI_H

#include "record.h"

/* Печатает меню программы. */
void ui_print_menu(void);

/* Спрашивает число от min до max и повторяет вопрос,
   пока пользователь не введёт число правильно.
   Возвращает введённое число. */
int ui_read_int(const char *prompt, int min, int max);

/* Печатает таблицу записей: сервис, логин, пароль звёздочками. */
void ui_print_table(const Record records[], int count);

/* Ищет записи, в названии сервиса которых есть строка query,
   печатает найденные. Возвращает, сколько нашлось. */
int ui_find(const Record records[], int count, const char *query);

/* Спрашивает слово (без пробелов, не пустое, короче size символов).
   Повторяет вопрос, пока ввод не подойдёт.
   Возвращает 0 при успехе, -1 если ввод закончился (Ctrl+D). */
int ui_read_word(const char *prompt, char *out, int size);

#endif