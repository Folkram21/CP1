#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include "archiver_utils.h"

#define BUFF_SIZE 100 // размер массива

int main() {

	setlocale(LC_CTYPE, "RUS");

	Event buffer[BUFF_SIZE]; // буфер
	srand(time(NULL)); // устанавливаем зерно

	// заполнение буфера вручную
	for (int i = 0; i < BUFF_SIZE; i++) {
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

		if (check_regulation(buffer, BUFF_SIZE)) {
			rem_dupl(buffer, BUFF_SIZE); // удвляем дубликаты
			arch2file(buffer, BUFF_SIZE); // архивируем буфер в файл
		}
		printf("\n");
	}

	buffer_content(buffer, BUFF_SIZE);

	return 0;
}
