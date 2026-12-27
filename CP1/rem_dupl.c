#include "archiver_utils.h"
#include <math.h>

// удаление дупликатов
int rem_dupl(Event* buffer, int* buff_size) {

	int remove = 0; // счётчик 
	int size = *buff_size;

	printf("Начинаем процесс удаления дубликатов...");

	// сравниваем каждый элемент с другими
	for (int i = 0; i < size; i++) {

		for (int j = i + 1; j < size; j++) {

			if (buffer[i].node == buffer[j].node &&
				buffer[i].connections == buffer[j].connections &&
				abs(buffer[i].load - buffer[j].load) <= 1) {

				// сдвигаем элементы влево
				for (int k = j; k < size - 1; k++)
					buffer[k] = buffer[k + 1];
				size--; // уменьшаем размер массива
				j--;
				remove++;
			}
		}
	}

	// вывод информации
	printf("\nУдалено %d дубликатов.\n", remove);

	*buff_size = size; // возвращаем количество элементов глобально
	return 0;
}
