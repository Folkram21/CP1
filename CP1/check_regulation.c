#include "archiver_utils.h"

// проверка заполнености на 96%
int check_regulation(Event* buffer, int buff_size) {

	int regulation = 0;
	int valid = 0;

	regulation = round(buff_size/100 * 96);

	for (int i = 0; i < buff_size; i++) {
		if (buffer[i].valid == 1)
			valid++;
	}

	if (valid >= regulation) 
		return 1;

	return 0;
}
