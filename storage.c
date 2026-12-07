#include <stdio.h>
#include "storage.h"

int load_records(const char *filename, Record records[], int max)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;               /* файла нет: просто пустое хранилище */
    }

    char line[256];
    int count = 0;

    while (count < max && fgets(line, sizeof(line), f) != NULL) {
        Record r;
        if (sscanf(line, "%63s %63s %63s", r.service, r.login, r.password) == 3) {
            records[count] = r;
            count++;
        } else {
            printf("Пропущена битая строка: %s", line);
        }
    }

    fclose(f);
    return count;
}

int save_records(const char *filename, const Record records[], int count)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s %s %s\n",
                records[i].service, records[i].login, records[i].password);
    }

    fclose(f);
    return 0;
}