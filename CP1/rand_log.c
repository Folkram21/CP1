#include "archiver_utils.h"
#include <stdio.h>
#include <stdlib.h>

// создание лога со случайными данными
Event rand_log(void) {

	// поля структуры
	char hour[3];
	char minute[3];
	int node;
	int conn;
	int load;

	int r_hour = rand() % 24; // случайное число от 0 до 23 (часы)
	int r_minute = rand() % 60; // случайное число от 0 до 59 (минуты)
	int r_node = rand() % 100; // случайное число от 0 до 99 (прочее)
	int r_conn = rand() % 100000; // случайное число от 0 до 99 999 (прочее)
	int r_load = rand() % 1000; // случайное число от 0 до 999 (прочее)

	// заполнение полей
	hour[0] = (char)((r_hour / 10) + '0');
	hour[1] = (char)((r_hour % 10) + '0');
	hour[2] = '\0';
	minute[0] = (char)((r_minute / 10) + '0');
	minute[1] = (char)((r_minute % 10) + '0');
	minute[2] = '\0';
	node = r_node;
	conn = r_conn;
	load = r_load;

	// вывод записи
	printf("Запись [%2s:%2s %d %d %d] сохранена.\n", hour, minute, node, conn, load);

	// копирование в поля структуры
	Event rand_log;
	strncpy(rand_log.h, hour, sizeof(rand_log.h) - 1); // копирование строки
	rand_log.h[sizeof(rand_log.h) - 1] = '\0';
	strncpy(rand_log.m, minute, sizeof(rand_log.m) - 1);
	rand_log.m[sizeof(rand_log.m) - 1] = '\0';
	rand_log.node = node;
	rand_log.connections = conn;
	rand_log.load = load;
	rand_log.valid = 1;

	return rand_log;
}
