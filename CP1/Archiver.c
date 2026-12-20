#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include "archiver_utils.h"

#define BUFF_SIZE 2 // размер буффера

int main(void) {

	setlocale(LC_CTYPE, "RUS");

	// берём память для буфера из "кучи"
	Event* buffer = malloc(sizeof(Event) * BUFF_SIZE);

	// проверка успешного выделения памяти
	if (buffer == NULL) {
		printf("Ошибка памяти.\n");
		return 1;
	}

	int b_size = BUFF_SIZE;
	int reg = 0;
	srand(time(NULL)); // устанавливаем зерно

	char line[100]; // буфер для ввода варианта

	do {
		printf("Заполнить буфер автоматически? (y/n) -> ");
		fgets(line, sizeof(line), stdin); // получаем строку

		if (line[0] == 'y') {
			for (int i = 0; i < b_size; i++) {

				printf("[%d]: ", i + 1);
				buffer[i] = rand_log(); // вставляем случайный лог

				reg = check_regulation(b_size, i);

				if (reg != 0) {
					rem_dupl(buffer, &reg); // удаляем дубликаты
					arch2file(buffer, reg); // архивируем буфер в файл
					break;
				}
			}
		}

		// заполнение буфера вручную
		else if (line[0] == 'n') {

			for (int i = 0; i < b_size; i++) {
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
					printf("Пропуск лога[%d].\n\n", i);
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

				reg = check_regulation(b_size, i);

				if (reg != 0) {
					rem_dupl(buffer, &reg); // удаляем дубликаты
					arch2file(buffer, reg); // архивируем буфер в файл
					break;
				}
				printf("\n");
			}
		}

		else {
			printf("Неизвестная команда.Повторите ввод.\n\n");
			continue;
		}

	} while (line[0] != 'y' && line[0] != 'n');

	// отображение содержимого буфера
	// buffer_content(buffer, b_size);

	free(buffer); // освобождение памяти
	buffer = NULL; // для предотвращения ошибок
	return 0;
}
