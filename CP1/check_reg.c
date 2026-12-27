#include "archiver_utils.h"

// функция для проверки выполнения регламента
int check_reg(Event* buffer, const int* regulation, int current) {

	int reg = *regulation;

	// проверка корректности регламента
	if (reg <= 0)
		return 2;

	reg--; // корректировка т.к. индексы от 0

	if (current >= reg) {
		printf("\nУсловия регламента архивации выполнены.\n");

		rem_dupl(buffer, regulation); // удаляем дубликаты
		arch2file(buffer, *regulation); // архивируем буфер в файл

		return 0; // выполнение условия
	}

	return 1; // ошибки нет, но условие не выполнено
}
