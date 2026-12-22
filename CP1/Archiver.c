#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include "archiver_utils.h"

#define REGULATION 96.0 // процент заполнения буфера

int main(void) {

	setlocale(LC_CTYPE, "RUS");

	// пустая запись для пропуска
	Event blank_log = {"00", "00", 0, 0, 0};

	int b_size = 0;
	// поиск % от буфера по регламенту
	int reg = (int)round((double)b_size / 100.0 * REGULATION) - 1;
	int is_reg = 0; // проверка регламента 
	srand(time(NULL)); // устанавливаем зерно

	char line[100]; // буфер для ввода варианта

	// ввод размера буфера
	printf("Введите размер буфера -> ");
	// проверка ввода
	if (scanf("%d", &b_size) != 1 || b_size <= 0 || b_size > 1000000) {
		printf("Ошибка в указании размера. Завершение работы...");
		return 1; // ошибка
	}

	int c;
	while ((c = getchar()) != '\n' && c != EOF) {} // очищаем поток

	// берём память для буфера из "кучи"
	Event* buffer = malloc(sizeof(Event) * b_size);

	// проверка успешного выделения памяти
	if (buffer == NULL) {
		printf("Ошибка памяти.\n");
		return 1;
	}

	do {
		printf("Заполнить буфер автоматически? (y/n) -> ");
		fgets(line, sizeof(line), stdin); // получаем строку

		// заполнение буфера случайными значениями
		if (line[0] == 'y') {
			for (int i = 0; i < b_size; i++) {

				printf("[%d]: ", i + 1);
				buffer[i] = rand_log(); // вставляем случайный лог

				// проверка регламента
				is_reg = check_reg(buffer, &reg, i);
				if (is_reg == 0)
					break;
			}
		}

		// заполнение буфера вручную
		else if (line[0] == 'n') {

			for (int i = 0; i < b_size; i++) {

				// проверка регламента
				is_reg = check_reg(buffer, &reg, i);
				if (is_reg == 0)
					break;

				printf("Ввод лога[%d] - y/yes\n"
					"Случайный лог[%d] - r/random\n"
					"Пропуск лога[%d] - s/skip\n"
					"Завершение ввода - e/exit\n"
					"Введите один из вариантов -> ", i + 1, i + 1, i + 1);

				char line[100]; // буфер для ввода варианта
				fgets(line, sizeof(line), stdin); // получаем строку

				if (line[0] == 'e') {
					printf("Завершение ввода.\n\n");
					break;
				}

				else if (line[0] == 's') {
					buffer[i] = blank_log; // записываем пустой
					printf("Пропуск лога[%d].\n\n", i+1);

					// дополнительная проверка регламента
					is_reg = check_reg(buffer, &reg, i);
					if (is_reg == 0)
						break;

					continue;
				}

				else if (line[0] == 'y')
					buffer[i] = create_log(); // вставляем созданный лог

				else if (line[0] == 'r') {
					buffer[i] = rand_log(); // вставляем случайный лог
				}

				else {
					printf("Неизвестная команда.Повторите ввод.\n\n");
					i--;
				}

				printf("\n");
			}
		}

		else {
			printf("Неизвестная команда.Повторите ввод.\n\n");
			continue;
		}

	} while (line[0] != 'y' && line[0] != 'n');

	free(buffer); // освобождение памяти
	buffer = NULL; // для предотвращения ошибок

	return 0;
}
