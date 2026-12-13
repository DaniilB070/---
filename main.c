#define _CRT_SECURE_NO_WARNINGS
#include "diary.h"
#include <locale.h>
#include <string.h>
#include <windows.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    double** measurements = NULL;
    int* counts = NULL;
    int days = 0;
    int loaded = 0;
    int choice = -1;

    do {
        printf("\nДНЕВНИК ИЗМЕРЕНИЙ\n");
        printf("1. Загрузить данные из файла\n");
        printf("2. Показать весь дневник\n");
        printf("3. Проанализировать отдельный день\n");
        printf("4. Показать общую статистику\n");
        printf("5. Найти измерения по условию\n");
        printf("6. Удалить день\n");
        printf("0. Завершить работу\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            flush_line();
            choice = -1;
            continue;
        }
        flush_line();

        if (choice == 1) {
            char name[260];
            printf("Имя файла: ");
            if (fgets(name, sizeof(name), stdin)) {
                size_t l = strlen(name);
                while (l > 0 && (name[l - 1] == '\n' || name[l - 1] == '\r')) {
                    name[--l] = '\0';
                }
                if (load_measurements(name, &measurements, &counts, &days)) {
                    loaded = 1;
                    printf("Загружено дней: %d\n", days);
                }
                else {
                    loaded = (days > 0);
                }
            }
        }
        else if (choice >= 2 && choice <= 6 && !loaded) {
            printf("Сначала загрузите данные из файла.\n");
        }
        else if (choice == 2) {
            print_diary(measurements, counts, days);
        }
        else if (choice == 3) {
            int d = 0;
            printf("Номер дня (1..%d): ", days);
            if (scanf("%d", &d) == 1 && d >= 1 && d <= days) {
                flush_line();
                analyze_day(measurements[d - 1], counts[d - 1], d);
            }
            else {
                flush_line();
                printf("Неверный номер дня.\n");
            }
        }
        else if (choice == 4) {
            print_overall_statistics(measurements, counts, days);
        }
        else if (choice == 5) {
            search_measurements(measurements, counts, days);
        }
        else if (choice == 6) {
            delete_day(&measurements, &counts, &days);
            loaded = (days > 0);
        }
    } while (choice != 0);

    free_diary(&measurements, &counts, &days);
    return 0;
}