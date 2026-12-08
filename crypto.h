#ifndef CRYPTO_H
#define CRYPTO_H

/* Сдвиг (0..93), вычисленный из мастер-пароля. */
int key_from_master(const char *master);

/* Шифр Цезаря по печатным символам ASCII (коды 33..126).
   Меняют строку на месте. Пробелы не появляются. */
void caesar_encrypt(char *s, int shift);
void caesar_decrypt(char *s, int shift);

#endif