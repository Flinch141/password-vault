#ifndef GENERATOR_H
#define GENERATOR_H

#define GEN_MIN_LEN 4
#define GEN_MAX_LEN 32

/* Записывает в out случайный пароль длины length.
   В out должно быть место минимум на length+1 символ.
   Перед первым вызовом в main нужно вызвать srand(time(NULL)). */
void generate_password(int length, char *out);

/* Оценка надёжности пароля от 0 до 100. */
int password_strength(const char *password);

#endif