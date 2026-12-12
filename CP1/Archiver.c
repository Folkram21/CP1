#include <stdio.h>

int main() {

	// структура Event для записей
	struct Event {
		char h[3]; // часы (3-й символ для /0)
		char m[3]; // минуты
		int node; // номер узла
		int connections; // номер соеденения
		int load; // числовой код загрузки данных
	};

	return 0;
}
