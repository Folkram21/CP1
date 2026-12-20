#include "archiver_utils.h"
#include <math.h>

// проверка заполнености на 96%
int check_regulation(int buff_size, int curr_size) {

	int regulation = 0; // необходимый %

	// вычисление необходимого количества записей
	regulation = (int)round((double)buff_size / 100.0 * 96.0) - 1;

	// проверка выполнения регламента
	if (curr_size >= regulation)
		return regulation + 1; // выполнение регламента

	return 0;
}
