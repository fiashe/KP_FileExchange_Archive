#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#define MAX_EVENTS 120
#define MAX_FILE_EVENTS 500
#define ARCHIVE_TIME_LIMIT 30
#define ARCHIVE_COUNT_LIMIT 20
#define MINUTES_IN_DAY 1440
typedef struct {
	int h;
	int m;
	int node;
	int uploads;
	int downloads;
} Event;
int parseEvent(const char* line, Event* e);
int addEvent(Event buffer[], int* count, const Event* e, int max_events);
int to_minutes(int h, int m);
int is_duplicate(Event a, Event b);
int filter_duplicates(Event buffer[], int* count, const Event new_events[], int new_count, int max_events);
int readEventsFromFile(const char* filename, Event events[], int max_events, int* skipped);
int shouldArchive(const Event buffer[], int count);
int writeArchive(const char* filename, const Event archive[], int count);
int findMaxUploads(const Event events[], int count);
int compareByUploads(const void* a, const void* b);
void sortEvents(Event events[], int count);
int main() {
	Event buffer[MAX_EVENTS];
	int count = 0;
	int choice = 0;
	int total_received = 0;
	int total_before_filter = 0;
	int total_duplicates = 0;
	int total_archived = 0;
	setlocale(LC_ALL, "RUS");
	printf("\tЗдравствуй, пользователь!\n");
	printf("Данная программа создана студентом первого курса ВГТУ ФИТКБ бТИИ-261 Болотовым К.Р.\n");
	printf("для формирования и анализа архива событий сервиса файлового обмена (фильтрация дубликатов и архивация по регламенту)\n");
	while (choice != 6) {
		printf("============= Главное меню =================\n");
		printf("1. Загрузить события из файла\n");
		printf("2. Ввести событие вручную с клавиатуры\n");
		printf("3. Показать текущий буфер и статус регламента\n");
		printf("4. Показать статистику обработки\n");
		printf("5. Просмотреть файл архива\n");
		printf("6. Выход из программы\n");
		printf("Для продолжения введите номер команды: \n");
		if (scanf_s("%d", &choice) != 1) {
			choice = 0;
		}
		while (getchar() != '\n');
		switch (choice) {
		case 1: {
			char filename[100];
			printf("Введите имя файла для чтения (например, ../Events.txt): \n");
			if (fgets(filename, sizeof(filename), stdin) == NULL) {
				break;
			}
			filename[strcspn(filename, "\n")] = '\0';
			Event loaded[MAX_FILE_EVENTS];
			int skip_strings = 0;
			int loaded_count = readEventsFromFile(filename, loaded, MAX_FILE_EVENTS, &skip_strings);
			if (loaded_count < 0) {
				printf("Ошибка чтения файла\n");
				break;
			}
			int good_strings = 0;
			for (int i = 0; i < loaded_count; i++) {
				if (addEvent(buffer, &count, &loaded[i], MAX_EVENTS) == 0) {
					printf("Буфер заполнен\n");
					break;
				}
				total_received++;
				good_strings++;
				int by_rule = shouldArchive(buffer, count);
				if (by_rule == 1 || count >= MAX_EVENTS) {
					if (by_rule == 0) {
						printf("Буфер заполнен, выполняется принудительная архивация.\n");
					}
					Event clean[MAX_EVENTS];
					int clean_count = 0;
					int dup_count = filter_duplicates(clean, &clean_count, buffer, count, MAX_EVENTS);
					Event max_event = clean[findMaxUploads(clean, clean_count)];
					sortEvents(clean, clean_count);
					if (writeArchive("Archive.txt", clean, clean_count) == 0) {
						total_before_filter += count;
						total_duplicates += dup_count;
						total_archived += clean_count;
						printf("Успешная архивация! Получено за период: %d, дубликатов: %d, записано: %d\n", count, dup_count, clean_count);
						printf("Максимум отправок за период: |Время:%02d:%02d|Узел:%d|Отправки:%d|Скачивания:%d|\n", max_event.h, max_event.m, max_event.node, max_event.uploads, max_event.downloads);
						count = 0;
					}
					else {
						printf("Ошибка архивации!\n");
					}
				}
			}
			printf("Всего записалось логов: %d, Сколько отброшено: %d\n", good_strings, skip_strings);
			break;
		}
		case 2: {
			char arr[100];
			Event temp;
			if (count >= MAX_EVENTS) {
				printf("Буфер заполнен.\n");
				break;
			}
			printf("Введите строку в формате: ЧЧ:ММ УЗЕЛ ОТПРАВКИ СКАЧИВАНИЯ (10:15 1 250 40)\n");
			if (fgets(arr, sizeof(arr), stdin) == NULL) {
				break;
			}
			if (parseEvent(arr, &temp) == 0) {
				printf("Ошибка формата, лог не добавлен\n");
				break;
			}
			addEvent(buffer, &count, &temp, MAX_EVENTS);
			total_received++;
			printf("Событие добавлено!\n");
			int by_rule = shouldArchive(buffer, count);
			if (by_rule == 1 || count >= MAX_EVENTS) {
				if (by_rule == 0) {
					printf("Буфер заполнен, выполняется принудительная архивация.\n");
				}
				Event clean[MAX_EVENTS];
				int clean_count = 0;
				int dup_count = filter_duplicates(clean, &clean_count, buffer, count, MAX_EVENTS);
				Event max_event = clean[findMaxUploads(clean, clean_count)];
				sortEvents(clean, clean_count);
				if (writeArchive("Archive.txt", clean, clean_count) == 0) {
					total_before_filter += count;
					total_duplicates += dup_count;
					total_archived += clean_count;
					printf("Успешная архивация! Получено за период: %d, дубликатов: %d, записано: %d\n", count, dup_count, clean_count);
					printf("Максимум отправок за период: |Время:%02d:%02d|Узел:%d|Отправки:%d|Скачивания:%d|\n", max_event.h, max_event.m, max_event.node, max_event.uploads, max_event.downloads);
					count = 0;
				}
				else {
					printf("Ошибка архивации!\n");
				}
			}
			else {
				printf("Условие архивации (30 минут И 20 записей) еще не выполнено, событие остается в буфере\n");
			}
			break;
		}
		case 3: {
			if (count == 0) {
				printf("Буфер пуст.\n");
				break;
			}
			for (int i = 0; i < count; i++) {
				printf("|Время:%02d:%02d|Узел:%d|Отправки:%d|Скачивания:%d|\n", buffer[i].h, buffer[i].m, buffer[i].node, buffer[i].uploads, buffer[i].downloads);
			}
			int minutes = to_minutes(buffer[count - 1].h, buffer[count - 1].m) - to_minutes(buffer[0].h, buffer[0].m);
			if (minutes < 0) {
				minutes += MINUTES_IN_DAY;
			}
			printf("Разница во времени между последним и первым логом: %d минут, пороговое значение времени: %d\n", minutes, ARCHIVE_TIME_LIMIT);
			printf("Текущее количество записей: %d, пороговое количество: %d\n", count, ARCHIVE_COUNT_LIMIT);
			int max_index = findMaxUploads(buffer, count);
			printf("Максимум отправок в буфере: %d (время %02d:%02d, узел %d)\n", buffer[max_index].uploads, buffer[max_index].h, buffer[max_index].m, buffer[max_index].node);
			break;
		}
		case 4:
			printf("Сколько всего корректных сообщений поступило: %d\n", total_received);
			printf("Сколько записей находилось в буфере до очистки: %d\n", total_before_filter);
			printf("Сколько записей было отсеяно как дубликаты: %d\n", total_duplicates);
			printf("Сколько уникальных записей в итоге ушло в файл архива: %d\n", total_archived);
			break;
		case 5: {
			char line[100];
			int lines_read = 0;
			FILE* archive_file = fopen("Archive.txt", "r");
			printf("========Содержимое файла========\n");
			if (archive_file == NULL) {
				printf("Ошибка чтения.\n");
				break;
			}
			while (fgets(line, sizeof(line), archive_file) != NULL) {
				printf("%s", line);
				lines_read++;
			}
			if (lines_read == 0) {
				printf("Архив пуст\n");
			}
			else {
				printf("Всего строк в архиве: %d\n", lines_read);
			}
			fclose(archive_file);
			break;
		}
		case 6:
			printf("Завершение работы программы\n");
			break;
		default:
			printf("Некорректная команда, введите цифру от 1 до 6!\n");
		}
	}
	return 0;
}
// Разбор строки "ЧЧ:ММ УЗЕЛ ОТПРАВКИ СКАЧИВАНИЯ" и проверка границ полей
int parseEvent(const char* line, Event* e) {
	char extra;
	int parsed = sscanf(line, "%d:%d %d %d %d %c", &e->h, &e->m, &e->node, &e->uploads, &e->downloads, &extra);
	if (parsed == 5 && e->h >= 0 && e->h < 24 && e->m >= 0 && e->m < 60 && e->node >= 0 && e->uploads >= 0 && e->downloads >= 0) {
		return 1;
	}
	else {
		return 0;
	}
}
// Добавление события в конец массива с контролем переполнения
int addEvent(Event buffer[], int* count, const Event* e, int max_events) {
	if (*count >= max_events) {
		return 0;
	}
	buffer[*count] = *e;
	(*count)++;
	return 1;
}
// Перевод времени в минуты от начала суток
int to_minutes(int h, int m) {
	int mh = h * 60 + m;
	return mh;
}
// Дубликат: совпадают все поля, кроме времени
int is_duplicate(Event a, Event b) {
	if (a.node == b.node && a.uploads == b.uploads && a.downloads == b.downloads) {
		return 1;
	}
	else {
		return 0;
	}
}
// Перенос уникальных событий из new_events в buffer, возвращает число дубликатов
int filter_duplicates(Event buffer[], int* count, const Event new_events[], int new_count, int max_events) {
	int dup_count = 0;
	for (int i = 0; i < new_count; i++) {
		int is_dub = 0;
		for (int j = 0; j < *count; j++) {
			if (is_duplicate(buffer[j], new_events[i]) == 1) {
				is_dub = 1;
				break;
			}
		}
		if (is_dub == 1) {
			dup_count++;
		}
		else {
			addEvent(buffer, count, &new_events[i], max_events);
		}
	}
	return dup_count;
}
// Чтение корректных событий из файла, в skipped - число отброшенных строк
int readEventsFromFile(const char* filename, Event events[], int max_events, int* skipped) {
	int count = 0;
	char line[256];
	*skipped = 0;
	FILE* f = fopen(filename, "r");
	if (f == NULL) {
		return -1;
	}
	while (fgets(line, sizeof(line), f) != NULL) {
		if (count == max_events) {
			break;
		}
		if (parseEvent(line, &events[count]) == 1) {
			count++;
		}
		else {
			(*skipped)++;
		}
	}
	fclose(f);
	return count;
}
// Регламент: прошло не менее 30 минут И накоплено не менее 20 записей
int shouldArchive(const Event buffer[], int count) {
	if (count == 0) {
		return 0;
	}
	int minutes = to_minutes(buffer[count - 1].h, buffer[count - 1].m) - to_minutes(buffer[0].h, buffer[0].m);
	if (minutes < 0) {
		minutes = minutes + MINUTES_IN_DAY;
	}
	if (minutes >= ARCHIVE_TIME_LIMIT && count >= ARCHIVE_COUNT_LIMIT) {
		return 1;
	}
	else {
		return 0;
	}
}
// Дозапись архива в конец файла
int writeArchive(const char* filename, const Event archive[], int count) {
	FILE* f = fopen(filename, "a");
	if (f == NULL) {
		return -1;
	}
	for (int i = 0; i < count; i++) {
		fprintf(f, "%02d:%02d %d %d %d\n", archive[i].h, archive[i].m, archive[i].node, archive[i].uploads, archive[i].downloads);
	}
	fclose(f);
	return 0;
}
// Поиск записи с максимальным числом отправленных файлов, возвращает индекс или -1
int findMaxUploads(const Event events[], int count) {
	if (count == 0) {
		return -1;
	}
	int best = 0;
	for (int i = 1; i < count; i++) {
		if (events[i].uploads > events[best].uploads) {
			best = i;
		}
	}
	return best;
}
// Правило сравнения для qsort: по отправкам, при равенстве - по времени
int compareByUploads(const void* a, const void* b) {
	const Event* first = (const Event*)a;
	const Event* second = (const Event*)b;
	if (first->uploads < second->uploads) {
		return -1;
	}
	if (first->uploads > second->uploads) {
		return 1;
	}
	return to_minutes(first->h, first->m) - to_minutes(second->h, second->m);
}
// Сортировка событий по возрастанию числа отправок
void sortEvents(Event events[], int count) {
	qsort(events, count, sizeof(Event), compareByUploads);
}
