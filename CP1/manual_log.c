#include "archiver_utils.h"
#include <stdio.h>

int manual_log(Event* buffer, int buff_size) {

	// заполнение буфера вручную
	for (int i = 0; i < buff_size; i++) {
		printf("Ввод лога[%d] - y/yes\n"
			"Пропуск лога[%d] - s/skip\n"
			"Завершение ввода - e/exit\n"
			"Введите один из вариантов -> ", i + 1, i + 1);

		char line[100]; // буфер для ввода варианта
		fgets(line, sizeof(line), stdin); // получаем строку

		if (line[0] == 'e') {
			printf("Завершение ввода.\n\n");
			break;
		}
		else if (line[0] == 's') {
			printf("Пропуск лога[%d].\n\n", i);
			continue;
		}
		else if (line[0] == 'y') {
			buffer[i] = create_log(); // вставляем созданный лог
			printf("\n");
		}
		else {
			printf("Неизвестная команда.Повторите ввод.\n\n");
			i--;
		}
	}

	return 0;
}
