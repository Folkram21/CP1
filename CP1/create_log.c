#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "archiver_utils.h"

// создание структуры Event с введёнными значениями
Event create_log(void) {

	char hour[3];
	char minute[3];
	int node;
	int connections;
	int load;

	int suc = 0;

	printf("Формат: hour minute node connections load -> ");
	scanf("%2s %2s %d %d %d", hour, minute, &node, &connections, &load);

	// очищаем поток
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}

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

	return log; // возвращение структуры
}
