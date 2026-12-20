#ifndef ARCHIVER_UTILS_H
#define ARCHIVER_UTILS_H

// заголовочный файл для работы архиватора

// структура Event для записей
typedef struct Event {
	char h[3]; // часы (3-й символ для /0)
	char m[3]; // минуты
	int node; // номер узла
	int connections; // номер соеденения
	int load; // числовой код загрузки данных
	int valid; // флаг валидности
} Event;

Event create_log(void); // ручное создание записи (лога)
Event rand_log(void); // автоматическое создание записи (лога)
void buffer_content(Event* buffer, int buff_size); // вывод содержимого буффера
int check_regulation(Event* buffer, int buff_size); // проверка регламента архивации
int rem_dupl(Event* buffer, int buff_size); // работа с дубликатами
int arch2file(Event* buffer, int buff_size); // архивация в файл

#endif