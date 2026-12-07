#ifndef RECORD_H
#define RECORD_H

#define MAX_RECORDS 50
#define MAX_LEN 64

typedef struct {
    char service[MAX_LEN];
    char login[MAX_LEN];
    char password[MAX_LEN];
} Record;

#endif