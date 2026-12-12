#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "archiver_utils.h"

#define BUFF_SIZE 10

int main() {

	setlocale(LC_CTYPE, "RUS");

	Event buffer[BUFF_SIZE]; // буфер
	int option = 0;

	// заполнение буфера вручную
	for (int i = 0; i < BUFF_SIZE; i++) {
		printf("Для ввода лога[%d] введите 1, для завершения введите 0 -> ", i+1);
		scanf("%d", &option);

		if (!option) {
			printf("Завершение ввода");
			break;
		}

		buffer[i] = input_log();
	}

	return 0;
}
