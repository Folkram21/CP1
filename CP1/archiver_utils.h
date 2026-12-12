#ifndef ARCHIVER_UTILS_H
#define ARCHIVER_UTILS_H

// структура Event для записей
typedef struct Event {
	char h[3]; // часы (3-й символ для /0)
	char m[3]; // минуты
	int node; // номер узла
	int connections; // номер соеденения
	int load; // числовой код загрузки данных
	int valid; // флаг валидности
} Event;

Event create_log(void);
void buffer_content(Event* buffer, int buff_size);
int check_regulation(Event* buffer, int buff_size);
int rem_dupl(Event* buffer, int buff_size);
int arch2file(Event* buffer, int buff_size);

#endif