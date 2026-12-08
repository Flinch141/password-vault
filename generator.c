#include <stdlib.h>
#include <string.h>
#include "generator.h"

void generate_password(int length, char *out)
{
    const char chars[] =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%^&*-_=+?";
    int n = (int)strlen(chars);

    for (int i = 0; i < length; i++) {
        out[i] = chars[rand() % n];
    }
    out[length] = '\0';
}

int password_strength(const char *password)
{
    int len = (int)strlen(password);
    int lower = 0, upper = 0, digit = 0, other = 0;

    if (len == 0) return 0;

    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (c >= 'a' && c <= 'z') lower = 1;
        else if (c >= 'A' && c <= 'Z') upper = 1;
        else if (c >= '0' && c <= '9') digit = 1;
        else other = 1;
    }

    int score = (len > 10 ? 10 : len) * 4;          /* до 40 баллов за длину */
    score += (lower + upper + digit + other) * 15;  /* до 60 за разнообразие */

    if (score > 100) score = 100;
    return score;
}