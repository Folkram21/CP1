#include "archiver_utils.h"

// отображение контента буфера
void buffer_content(Event* buffer, int buff_size) {

	int valid_log = 0; // счётчик валидных записей

	// заголовки
	printf("--------------------------------------------------\n");
	printf("|   лог    |час:минута| узел |соеденения|загрузка|\n");
	printf("--------------------------------------------------\n");

	// перебор содержимого буффера
	for (int i = 0; i < buff_size; i++) {
		if (buffer[i].valid == 1) {
			printf("|log[%5d]|   %2s:%2s  |%6d|%10d|%8d|\n",
				i, buffer[i].h, buffer[i].m, buffer[i].node,
				buffer[i].connections, buffer[i].load);
			valid_log++;
		}
		else
			continue;
	}

	printf("--------------------------------------------------\n");

	// вывод информации
	if (valid_log == 0)
		printf("Буфер не содержит валидных записей.\n");
	else
		printf("Буфер содержит %d валидных записей из %d возможных.\n", valid_log, buff_size);
}
