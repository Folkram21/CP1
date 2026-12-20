#include "archiver_utils.h"
#include <math.h>

// удаление дупликатов
int rem_dupl(Event* buffer, int buff_size) {

	int remove = 0; // счётчик 

	for (int i = 1; i < buff_size; i++) {
		if (buffer[i].node == buffer[i - 1].node &&
			buffer[i].connections == buffer[i - 1].connections &&
			abs(buffer[i].load - buffer[i - 1].load) <= 1) {
			buffer[i].valid = 0; // делаем дубликат невалидным
			remove++;
		}
	}

	// вывод информации
	printf("\nУдалено %d дубликатов.\n", remove);

	return 0;
}
