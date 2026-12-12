#include <stdio.h>
#include <locale.h>
#include "archiver_utils.h"

int main() {

	setlocale(LC_CTYPE, "RUS");

	Event buffer[10];

	for (int i = 0; i < 10; i++) {
		buffer[i] = input_log();
		printf("%s %s %d %d %d\n", 
			buffer[i].h, buffer[i].m, buffer[i].node, 
			buffer[i].connections, buffer[i].load);
	}

	return 0;
}
