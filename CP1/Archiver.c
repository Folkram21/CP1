#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "archiver_utils.h"

#define BUFF_SIZE 10

int main() {

	setlocale(LC_CTYPE, "RUS");

	Event buffer[BUFF_SIZE]; // буфер

	input_logs(buffer, BUFF_SIZE);
	buffer_content(buffer, BUFF_SIZE);

	return 0;
}
