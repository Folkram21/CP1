#define _CRT_SECURE_NO_WARNINGS
#include "archiver_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// архивация в файл
int arch2file(Event* buffer, int buff_size) {

	// пустой буфер
	if (buff_size == 0) {
		printf("Буфер пуст. Отмена процесса архивации...\n");
		return 1;
	}

	int save = 0;
	FILE* file;
	// работа со временем
	time_t now = time(NULL);
	struct tm* lt = localtime(&now);

	// извлекаем дату в строку
	char datestr[32];
	strftime(datestr, sizeof(datestr), "%Y-%m-%d_%H-%M-%S", lt);
	// собираем путь и дату в названии файла
	char filename[64];
	snprintf(filename, sizeof(filename), "log_%s.txt", datestr);

	file = fopen(filename, "w"); // путь для файла

	printf("\nСоздаём файл архивации...\n");

	// проверка успешной работы с файлом
	if (file == NULL) {
		printf("Ошибка при создании файла.\n");
		return 2; // код ошибки
	}

	// запись структур в файл архивации
	for (int i = 0; i < buff_size; i++) {
		fprintf(file, "%2s:%2s %d %d %d\n",
			buffer[i].h, buffer[i].m, buffer[i].node,
			buffer[i].connections, buffer[i].load);
		save++;
	}

	// вывод информации
	printf("Архивация прошла успешно.\n"
		"Файл - %s.\n"
		"Всего сохранено %d записей\n", filename, save);

	fclose(file); // закрытие файла

	return 0;
}
