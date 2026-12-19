#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

//  функція з лабараторної 1 (варіант 1)
double f(double x) {
    return pow(x, 4) - 5 * pow(x, 3) - 0.25 * pow(x, 2) + 2;
}

// Функція зчитування вхідних даних з текстового файлу
int readInputFile(const char *filename, double *X1, double *X2, unsigned int *N, double *delta, char *group, char *student) {
    FILE *fin = fopen(filename, "r");
    if (fin == NULL) {
        printf("Pomylka vidkryttya vkhidnoho failu %s!\n", filename);
        return 0;
    }

    fscanf(fin, "%lf", X1);
    fscanf(fin, "%lf", X2);
    fscanf(fin, "%u", N);
    fscanf(fin, "%lf", delta);

    // Зчитування рядків
    fgetc(fin);
    fgets(group, 50, fin);
    group[strcspn(group, "\r\n")] = 0; // Видалення символу переносу рядка

    fgets(student, 100, fin);
    student[strcspn(student, "\r\n")] = 0;

    fclose(fin);
    return 1;
}

// Функція запису результатів табулювання у вихідний текстовий файл
void writeTextFile(const char *filename, double X1, double X2, unsigned int N, double delta, const char *group, const char *student) {
    FILE *fout = fopen(filename, "w");
    if (fout == NULL) {
        printf("Pomylka stvorennya vykhidnoho tekstovoho failu!\n");
        return;
    }

    fprintf(fout, "X1=%.2lf, X2=%.2lf, delta=%.2lf\n", X1, X2, delta);
    fprintf(fout, "************************************\n");
    fprintf(fout, "*    N     *     X      *   F(X)   *\n");
    fprintf(fout, "************************************\n");
    fprintf(fout, "+----------+------------+----------+\n");

    double x = X1;
    for (unsigned int i = 1; i <= N; i++) {
        double y = f(x);
        fprintf(fout, "|%10u|%12.2lf|%10.2lf|\n", i, x, y);
        fprintf(fout, "+----------+------------+----------+\n");
        x += delta;
    }


    fprintf(fout, "\nHrupa: %s\n", group);
    fprintf(fout, "Vykonav: %s\n", student);

    fclose(fout);
    printf("Tekstovyy fail '%s' uspishno stvoreno.\n", filename);
}

// Функція запису кількості точок та пар (x, f(x)) у бінарний файл
void writeBinaryFile(const char *filename, double X1, unsigned int N, double delta) {
    FILE *fbin = fopen(filename, "wb");
    if (fbin == NULL) {
        printf("Pomylka stvorennya binarnoho failu!\n");
        return;
    }


    fwrite(&N, sizeof(unsigned int), 1, fbin);

    // Послідовне записування пари (x, f(x)) типу double
    double x = X1;
    for (unsigned int i = 0; i < N; i++) {
        double y = f(x);
        fwrite(&x, sizeof(double), 1, fbin);
        fwrite(&y, sizeof(double), 1, fbin);
        x += delta;
    }

    fclose(fbin);
    printf("Binarnyy fail '%s' uspishno stvoreno.\n", filename);
}

// Функція зчитування з бінарного файлу в динамічний масив та виведення на екран
void readAndPrintBinaryFile(const char *filename) {
    FILE *fbin = fopen(filename, "rb");
    if (fbin == NULL) {
        printf("Pomylka vidkryttya binarnoho failu dlya chytannya!\n");
        return;
    }

    unsigned int N = 0;
    // Зчитування першого значення — кількість рядків таблиці
    fread(&N, sizeof(unsigned int), 1, fbin);

    // Виділення динамічного масиву розміром 2*N елементів типу double
    double *data = (double *)malloc(2 * N * sizeof(double));
    if (data == NULL) {
        printf("Pomylka vydilennya pamati!\n");
        fclose(fbin);
        return;
    }

    // Зчитування всіч 2*N чисел у динамічний масив
    fread(data, sizeof(double), 2 * N, fbin);
    fclose(fbin);

    // Вивід таблиці
    printf("\nDani, zchytani z binarnoho failu (N = %u):\n", N);
    printf("+----------+------------+----------+\n");
    printf("|  Tochka  |     X      |   F(X)   |\n");
    printf("+----------+------------+----------+\n");

    for (unsigned int i = 0; i < N; i++) {
        double x = data[2 * i];
        double y = data[2 * i + 1];
        printf("|%10u|%12.2lf|%10.2lf|\n", i + 1, x, y);
        printf("+----------+------------+----------+\n");
    }

    // Звільнення динамічної пам'яті
    free(data);
}

int main() {
    double X1, X2, delta;
    unsigned int N;
    char group[50];
    char student[100];

    // 1: Зчитування даних із вхідного текстового файлу.
    if (!readInputFile("input.txt", &X1, &X2, &N, &delta, group, student)) {
        return 1; // Завершуємо роботу, якщо файл не знайдено
    }

    // 2: Запис таблиці, групи та прізвища у текстовий файл.
    writeTextFile("output.txt", X1, X2, N, delta, group, student);

    // 3: Запис кількості точок та значень у бінарний файл.
    writeBinaryFile("data.bin", X1, N, delta);

    // 4: Читання з бінарного файлу в динамічний масив та вивід на екран.
    readAndPrintBinaryFile("data.bin");

    return 0;
}
