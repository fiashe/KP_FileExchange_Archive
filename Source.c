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
int main() {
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
