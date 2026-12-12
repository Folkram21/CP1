#include "archiver_utils.h"
#include <math.h>

int rem_dupl(Event* buffer, int buff_size) {

	for (int i = 1; i < buff_size; i++) {
		if (buffer[i].node == buffer[i - 1].node &&
			buffer[i].connections == buffer[i - 1].connections &&
			abs(buffer[i].load - buffer[i - 1].load) <= 1)
			buffer[i].valid = 0; // делаем дубликат невалидным
	}

	return 0;

}
