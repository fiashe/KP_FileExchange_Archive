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
int main() {
	return 0;
}
