#include "archiver_utils.h"
#include <math.h>

// проверка заполнености на 96%
int check_regulation(Event* buffer, int buff_size) {

	int regulation = 0; // необходимый %
	int valid = 0; // количество валидных записей

	regulation = (int)round((double)buff_size / 100.0 * 96.0);

	for (int i = 0; i < buff_size; i++) {
		if (buffer[i].valid == 1)
			valid++;
	}

	if (valid >= regulation) 
		return 1;

	return 0;
}
