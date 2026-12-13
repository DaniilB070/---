#ifndef DIARY_H
#define DIARY_H

#include <stdio.h>
#include <stdlib.h>

int load_measurements(const char* filename, double*** measurements, int** counts, int* days);
void print_diary(double* const* measurements, const int* counts, int days);
double calculate_day_average(const double* values, int count);
double calculate_total_average(double* const* measurements, const int* counts, int days);
void analyze_day(const double* values, int count, int day_no);
void print_overall_statistics(double* const* measurements, const int* counts, int days);
void search_measurements(double* const* measurements, const int* counts, int days);
int delete_day(double*** measurements, int** counts, int* days);
void free_diary(double*** measurements, int** counts, int* days);

#endif#pragma once
