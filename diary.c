#define _CRT_SECURE_NO_WARNINGS
#include "diary.h"
#include <ctype.h>
#include <string.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void free_diary(double*** measurements, int** counts, int* days) {
    if (measurements && *measurements) {
        int n = (days && *days > 0) ? *days : 0;
        for (int i = 0; i < n; i++) {
            free((*measurements)[i]);
        }
        free(*measurements);
        *measurements = NULL;
    }
    if (counts && *counts) {
        free(*counts);
        *counts = NULL;
    }
    if (days) {
        *days = 0;
    }
}

int load_measurements(const char* filename, double*** measurements, int** counts, int* days) {
    if (!filename || !measurements || !counts || !days) {
        return 0;
    }
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Ошибка открытия файла.\n");
        return 0;
    }

    double** rows = NULL;
    int* cnts = NULL;
    int d = 0;
    int line_no = 0;
    char buf[4096];

    while (fgets(buf, sizeof(buf), f)) {
        line_no++;
        const char* p = buf;
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            printf("Ошибка в строке %d: пустая строка.\n", line_no);
            fclose(f);
            free_diary(&rows, &cnts, &d);
            return 0;
        }

        double* vals = NULL;
        int cnt = 0;
        while (*p) {
            while (*p && isspace((unsigned char)*p)) {
                p++;
            }
            if (!*p) {
                break;
            }
            char* end = NULL;
            double v = strtod(p, &end);
            if (end == p) {
                printf("Ошибка в строке %d: некорректное число.\n", line_no);
                free(vals);
                fclose(f);
                free_diary(&rows, &cnts, &d);
                return 0;
            }
            while (*end && !isspace((unsigned char)*end)) {
                end++;
            }
            double* tv = (double*)realloc(vals, (size_t)(cnt + 1) * sizeof(double));
            if (!tv) {
                free(vals);
                fclose(f);
                free_diary(&rows, &cnts, &d);
                return 0;
            }
            vals = tv;
            vals[cnt++] = v;
            p = end;
        }

        double** tr = (double**)realloc(rows, (size_t)(d + 1) * sizeof(double*));
        int* tc = (int*)realloc(cnts, (size_t)(d + 1) * sizeof(int));
        if (!tr || !tc) {
            free(tr ? tr : rows);
            free(tc ? tc : cnts);
            free(vals);
            fclose(f);
            return 0;
        }
        rows = tr;
        cnts = tc;
        rows[d] = vals;
        cnts[d] = cnt;
        d++;
    }

    fclose(f);
    if (d == 0) {
        printf("Файл пуст.\n");
        return 0;
    }

    free_diary(measurements, counts, days);
    *measurements = rows;
    *counts = cnts;
    *days = d;
    return 1;
}

void print_diary(double* const* measurements, const int* counts, int days) {
    if (!measurements || !counts || days <= 0) {
        printf("Нет данных.\n");
        return;
    }
    for (int i = 0; i < days; i++) {
        printf("День %d:", i + 1);
        for (int j = 0; j < counts[i]; j++) {
            printf(" %.2f", measurements[i][j]);
        }
        printf("\n");
    }
}

double calculate_day_average(const double* values, int count) {
    if (!values || count <= 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return sum / (double)count;
}

double calculate_total_average(double* const* measurements, const int* counts, int days) {
    if (!measurements || !counts || days <= 0) {
        return 0.0;
    }
    double sum = 0.0;
    int total = 0;
    for (int i = 0; i < days; i++) {
        for (int j = 0; j < counts[i]; j++) {
            sum += measurements[i][j];
            total++;
        }
    }
    return total > 0 ? sum / (double)total : 0.0;
}

void analyze_day(const double* values, int count, int day_no) {
    if (!values || count <= 0) {
        printf("В дне %d нет измерений.\n", day_no);
        return;
    }
    double mn = values[0], mx = values[0], sum = values[0];
    for (int i = 1; i < count; i++) {
        if (values[i] < mn) mn = values[i];
        if (values[i] > mx) mx = values[i];
        sum += values[i];
    }
    printf("День %d: кол-во=%d, мин=%.2f, макс=%.2f, среднее=%.2f\n",
        day_no, count, mn, mx, sum / (double)count);
}

void print_overall_statistics(double* const* measurements, const int* counts, int days) {
    if (!measurements || !counts || days <= 0) {
        printf("Нет данных.\n");
        return;
    }
    int total = 0;
    double mn = measurements[0][0], mx = measurements[0][0];
    int best_d = 1, worst_d = 1;
    double best_a = calculate_day_average(measurements[0], counts[0]);
    double worst_a = best_a;

    for (int i = 0; i < days; i++) {
        for (int j = 0; j < counts[i]; j++) {
            double v = measurements[i][j];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            total++;
        }
        double a = calculate_day_average(measurements[i], counts[i]);
        if (a > best_a) { best_a = a; best_d = i + 1; }
        if (a < worst_a) { worst_a = a; worst_d = i + 1; }
    }

    printf("Всего измерений: %d\n", total);
    printf("Мин: %.2f, Макс: %.2f\n", mn, mx);
    printf("Среднее общее: %.2f\n", calculate_total_average(measurements, counts, days));
    printf("Макс среднее: День %d (%.2f)\n", best_d, best_a);
    printf("Мин среднее: День %d (%.2f)\n", worst_d, worst_a);
}

void search_measurements(double* const* measurements, const int* counts, int days) {
    if (!measurements || !counts || days <= 0) {
        printf("Нет данных.\n");
        return;
    }
    printf("1. Выше порога\n2. День с максимумом\n3. Дни со средним выше порога\nВыбор: ");
    int mode = 0;
    if (scanf("%d", &mode) != 1) {
        flush_line();
        return;
    }
    flush_line();

    if (mode == 1) {
        double thr = 0.0;
        printf("Порог: ");
        if (scanf("%lf", &thr) != 1) { flush_line(); return; }
        flush_line();
        for (int i = 0; i < days; i++) {
            for (int j = 0; j < counts[i]; j++) {
                if (measurements[i][j] > thr) {
                    printf("День %d: %.2f\n", i + 1, measurements[i][j]);
                }
            }
        }
    }
    else if (mode == 2) {
        double mx = measurements[0][0];
        for (int i = 0; i < days; i++) {
            for (int j = 0; j < counts[i]; j++) {
                if (measurements[i][j] > mx) mx = measurements[i][j];
            }
        }
        for (int i = 0; i < days; i++) {
            for (int j = 0; j < counts[i]; j++) {
                if (measurements[i][j] == mx) {
                    printf("День %d: %.2f\n", i + 1, measurements[i][j]);
                }
            }
        }
    }
    else if (mode == 3) {
        double thr = 0.0;
        printf("Порог среднего: ");
        if (scanf("%lf", &thr) != 1) { flush_line(); return; }
        flush_line();
        for (int i = 0; i < days; i++) {
            double a = calculate_day_average(measurements[i], counts[i]);
            if (a > thr) {
                printf("День %d: %.2f\n", i + 1, a);
            }
        }
    }
}

int delete_day(double*** measurements, int** counts, int* days) {
    if (!measurements || !counts || !days || *days <= 0) {
        return 0;
    }
    int day_no = 0;
    printf("Номер дня (1..%d): ", *days);
    if (scanf("%d", &day_no) != 1 || day_no < 1 || day_no > *days) {
        flush_line();
        printf("Неверный номер дня.\n");
        return 0;
    }
    flush_line();

    int idx = day_no - 1;
    free((*measurements)[idx]);

    int new_days = *days - 1;
    for (int i = idx; i < new_days; i++) {
        (*measurements)[i] = (*measurements)[i + 1];
        (*counts)[i] = (*counts)[i + 1];
    }

    if (new_days == 0) {
        free(*measurements);
        free(*counts);
        *measurements = NULL;
        *counts = NULL;
        *days = 0;
        return 1;
    }

    double** tm = (double**)realloc(*measurements, (size_t)new_days * sizeof(double*));
    if (tm) *measurements = tm;
    int* tc = (int*)realloc(*counts, (size_t)new_days * sizeof(int));
    if (tc) *counts = tc;
    *days = new_days;
    return 1;
}