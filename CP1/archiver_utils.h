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
} Event;

Event create_log(void); // ручное создание записи (лога)
Event rand_log(void); // автоматическое создание записи (лога)
int rem_dupl(Event* buffer, int* buff_size); // удаление дубликатов
int arch2file(Event* buffer, int buff_size); // архивация в файл
int check_reg(Event* buffer, int* regulation, const int current); // проверка регламента

#endif