#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include "archiver_utils.h"

#define REGULATION 96.0 // процент заполнения буфера

int main(void) {

	setlocale(LC_CTYPE, "RUS"); // рцсский язык

	// пустая запись для пропуска
	Event blank_log = {"00", "00", 0, 0, 0};
	srand(time(NULL)); // устанавливаем зерно
	char line[100]; // буфер для ввода варианта

	printf("\n			--Программа ARCHIVER--\n\n"
		"Предназначенна для заполнения буфера записями вида h:m node connection load,\n"
		"проверки регламента, удаления дубликатов и создания архива. Программой\n"
		"предусмотрен как ручной ввод с несколькими опциями (создание записи, случайная\n"
		"запись, пропуск и выход) так и автоматическое заполнение буфера записями.\n"
		"Перед началом работы, укажите размер буфера, с котором желаете работать.\n\n");

	int b_size = 0;
	// ввод размера буфера
	printf("Введите размер буфера -> ");
	// проверка ввода
	if (scanf("%d", &b_size) != 1 || b_size <= 0 || b_size > 1000000) {
		printf("Ошибка в указании размера. Завершение работы...");

		int c;
		while ((c = getchar()) != '\n' && c != EOF) {} // очищаем поток

		printf("\nНажмите любую клавишу для завершения работы.");
		getchar();
		return 1; // ошибка
	}

	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}

	// поиск % от буфера по регламенту
	int reg = (int)round((double)b_size / 100.0 * REGULATION);

	// берём память для буфера из "кучи"
	Event* buffer = malloc(sizeof(Event) * b_size);

	// проверка успешного выделения памяти
	if (buffer == NULL) {
		printf("Ошибка памяти.\n");
		printf("\nНажмите любую клавишу для завершения работы.");
		getchar();
		return 1;
	}

	// заполнение буфера
	do {
		printf("Заполнить буфер автоматически? (y/n) -> ");
		fgets(line, sizeof(line), stdin); // получаем строку

		printf("\n");

		// заполнение буфера случайными значениями
		if (line[0] == 'y') {
			for (int i = 0; i < b_size; i++) {

				printf("[%d]: ", i + 1);
				buffer[i] = rand_log(); // вставляем случайный лог

				// проверка регламента
				if (check_reg(buffer, &reg, i) == 0)
					break;
			}
		}

		// заполнение буфера вручную
		else if (line[0] == 'n') {

			for (int i = 0; i < b_size; i++) {

				printf("Ввод лога[%d] - y/yes\n"
					"Случайный лог[%d] - r/random\n"
					"Пропуск лога[%d] - s/skip\n"
					"Завершение ввода - e/exit\n"
					"Введите один из вариантов -> ", i + 1, i + 1, i + 1);

				char line[100]; // буфер для ввода варианта
				fgets(line, sizeof(line), stdin); // получаем строку

				// выход и досрочная архивация
				if (line[0] == 'e') {
					printf("Завершение ввода. Досрочная архивация...\n\n");

					b_size = i; // ограничиваем размер буфера до количества введённых элементов

					rem_dupl(buffer, &b_size); // удаляем дубликаты
					arch2file(buffer, b_size); // архивируем буфер в файл

					break;
				}

				// пропуск записи
				else if (line[0] == 's') {
					buffer[i] = blank_log; // записываем пустой
					printf("Пропуск лога[%d].\n", i+1);

					// дополнительная проверка регламента
					if (check_reg(buffer, &reg, i) == 0)
						break;
				}

				// ручная запись
				else if (line[0] == 'y')
					buffer[i] = create_log();

				// случайная запись
				else if (line[0] == 'r') {
					buffer[i] = rand_log();
				}

				else {
					printf("\nНеизвестная команда. Повторите ввод.\n");
					i--; // остаёмся на той же итерации
				}

				// проверка регламента
				if (check_reg(buffer, &reg, i) == 0)
					break;

				printf("\n");
			}
		}

		else {
			printf("Неизвестная команда. Повторите ввод.\n");
			continue;
		}

	} while (line[0] != 'y' && line[0] != 'n');

	free(buffer); // освобождение памяти
	buffer = NULL; // для предотвращения ошибок

	printf("\nНажмите любую клавишу для завершения работы.");
	getchar();

	return 0;
}
