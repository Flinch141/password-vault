#ifndef STORAGE_H
#define STORAGE_H

#include "record.h"

/* Читает записи из файла в массив records.
   Возвращает, сколько записей прочитано.
   Если файла нет или он пустой, вернёт 0. Битые строки пропускает. */
int load_records(const char *filename, Record records[], int max);

/* Записывает count записей в файл.
   Возвращает 0 при успехе, -1 при ошибке. */
int save_records(const char *filename, const Record records[], int count);

#endif