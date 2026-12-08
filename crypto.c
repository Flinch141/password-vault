#include "crypto.h"

#define FIRST 33
#define COUNT 94   /* символов с кода 33 по 126 */

int key_from_master(const char *master)
{
    int sum = 0;
    for (int i = 0; master[i] != '\0'; i++) {
        sum += (unsigned char)master[i];
    }
    return sum % COUNT;
}

void caesar_encrypt(char *s, int shift)
{
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= FIRST && s[i] < FIRST + COUNT) {
            s[i] = FIRST + (s[i] - FIRST + shift) % COUNT;
        }
    }
}

void caesar_decrypt(char *s, int shift)
{
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= FIRST && s[i] < FIRST + COUNT) {
            s[i] = FIRST + (s[i] - FIRST - shift + COUNT) % COUNT;
        }
    }
}