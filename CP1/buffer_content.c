#include "archiver_utils.h"

// отображение контента буфера
void buffer_content(Event* buffer, int buff_size) {
	// заголовки
	printf("--------------------------------------------------\n");
	printf("|   лог    |час:минута| узел |соеденения|загрузка|\n");
	printf("--------------------------------------------------\n");

	// перебор содержимого буффера
	for (int i = 0; i < buff_size; i++) {
		printf("|log[%5d]|   %2s:%2s  |%6d|%10d|%8d|\n",
			i, buffer[i].h, buffer[i].m, buffer[i].node,
			buffer[i].connections, buffer[i].load);
	}

	printf("--------------------------------------------------\n");
}
