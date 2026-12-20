#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <ctype.h>
#include "archiver_utils.h"

// создание структуры Event с введёнными значениями
Event create_log(void) {

	// поля структуры
	char hour[3];
	char minute[3];
	int node;
	int connections;
	int load;

	int suc = 0;
	int hour_check = 0;
	int minute_check = 0;

	// цикл для ввода и его проверки
	do {
		int c; // переменная для очистки потока

		printf("Формат: hour minute node connections load -> ");
		if(scanf("%2s %2s %d %d %d", hour, minute, &node, &connections, &load) != 5) {
			printf("\nОшибка в типе данных (при вводе символа вместо числового кода для узла, подключения или загрузки). Повторите попытку.\n");
			while ((c = getchar()) != '\n' && c != EOF) {} // очищаем поток
			continue;
		}

		while ((c = getchar()) != '\n' && c != EOF) {} // очищаем поток

		// проверка на символы во времени
		if (!isdigit(hour[0]) || !isdigit(hour[1]) || !isdigit(minute[0]) || !isdigit(minute[1])) {
			printf("\nОшибка в указании времени! Вы указали символ.\n");
			continue;
		}

		// вычитаем '0' для того,чтобы найти числовое значение
		hour_check = (hour[0] - '0') * 10 + (hour[1] - '0'); // проверка часов (первый символ - десятки)
		minute_check = (minute[0] - '0') * 10 + (minute[1] - '0'); // проверка минут (первый символ - десятки)

		// проверка, чтобы часы и минуты не выходили за диапазон
		if (hour_check > 23 || minute_check > 59) {
			printf("\nОшибка в указании времени! Укажите числа от 00 до 23 для часов и от 00 до 59 для минут.\n");
			continue;
		}

		// вывод в записи в случае успешного ввода
		printf("Ваша запись [%2s:%2s %d %d %d] сохранена.\n", hour, minute, node, connections, load);
		suc = 1;

	} while (suc == 0);

	// копирование значения для структуры
	Event log;
	strncpy(log.h, hour, sizeof(log.h) - 1); // копирование строки
	log.h[sizeof(log.h) - 1] = '\0';
	strncpy(log.m, minute, sizeof(log.m) - 1);
	log.m[sizeof(log.m) - 1] = '\0';
	log.node = node;
	log.connections = connections;
	log.load = load;
	log.valid = 1;

	return log; // возвращаем структуру
}
