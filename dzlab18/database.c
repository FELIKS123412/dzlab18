#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"

double trip_hours(const train_t *t) {
    int otb = t->h_otb * 60 + t->m_otb;
    int prib = t->h_prib * 60 + t->m_prib;
    if (prib <= otb) {
        prib += 24 * 60;
    }
    return (prib - otb) / 60.0;
}

double avg_speed(const train_t *t) {
    double hours = trip_hours(t);
    if (hours <= 0.0) {
        return 0.0;
    }
    return t->distance / hours;
}

void print_record(const train_t *t) {
    printf("Поезд %-5d | %-20s | Отб: %02d:%02d | Приб: %02d:%02d | %7.2f км | %6.2f км/ч\n",
           t->num, t->direction, t->h_otb, t->m_otb,
           t->h_prib, t->m_prib, t->distance, avg_speed(t));
}

void print_records(const train_t *trains, int n) {
    int i;
    printf("\nСписок поездов (всего %d):\n", n);
    printf("----------------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%2d) ", i + 1);
        print_record(&trains[i]);
    }
    printf("----------------------------------------------------------------------------------------\n");
}

void edit_record(train_t *trains, int n, int index) {
    int field;
    if (index < 0 || index >= n) {
        printf("Ошибка: неверный номер записи.\n");
        return;
    }
    printf("\nТекущая запись:\n");
    print_record(&trains[index]);
    printf("\nЧто изменить?\n");
    printf("1. Номер поезда\n");
    printf("2. Время отбытия\n");
    printf("3. Время прибытия\n");
    printf("4. Направление\n");
    printf("5. Расстояние\n");
    printf("Ваш выбор: ");
    if (scanf("%d", &field) != 1) {
        while (getchar() != '\n');
        printf("Ошибка ввода.\n");
        return;
    }
    switch (field) {
        case 1:
            printf("Новый номер поезда: ");
            scanf("%d", &trains[index].num);
            break;
        case 2:
            printf("Новое время отбытия (часы минуты): ");
            scanf("%d %d", &trains[index].h_otb, &trains[index].m_otb);
            break;
        case 3:
            printf("Новое время прибытия (часы минуты): ");
            scanf("%d %d", &trains[index].h_prib, &trains[index].m_prib);
            break;
        case 4:
            printf("Новое направление (без пробелов): ");
            scanf("%63s", trains[index].direction);
            break;
        case 5:
            printf("Новое расстояние (км): ");
            scanf("%lf", &trains[index].distance);
            break;
        default:
            printf("Неверный пункт меню.\n");
            return;
    }
    printf("\nОбновлённая запись:\n");
    print_record(&trains[index]);
}

train_t *search_record(train_t *trains, int n, int field) {
    int i, num;
    char dir[64];
    if (field == 1) {
        printf("Введите номер поезда: ");
        if (scanf("%d", &num) != 1) {
            while (getchar() != '\n');
            return NULL;
        }
        for (i = 0; i < n; i++) {
            if (trains[i].num == num) {
                return &trains[i];
            }
        }
    } else if (field == 2) {
        printf("Введите направление (без пробелов): ");
        if (scanf("%63s", dir) != 1) {
            while (getchar() != '\n');
            return NULL;
        }
        for (i = 0; i < n; i++) {
            if (strcmp(trains[i].direction, dir) == 0) {
                return &trains[i];
            }
        }
    } else {
        printf("Ошибка: неверное поле поиска.\n");
    }
    return NULL;
}

int cmp_num(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    if (t1->num < t2->num) return -1;
    if (t1->num > t2->num) return 1;
    return 0;
}

int cmp_dir(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    return strcmp(t1->direction, t2->direction);
}

int cmp_dist(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    if (t1->distance < t2->distance) return -1;
    if (t1->distance > t2->distance) return 1;
    return 0;
}

int cmp_speed(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    double s1 = avg_speed(t1);
    double s2 = avg_speed(t2);
    if (s1 < s2) return -1;
    if (s1 > s2) return 1;
    return 0;
}

void sort_records(train_t *trains, int n, int field) {
    switch (field) {
        case 1:
            qsort(trains, n, sizeof(train_t), cmp_num);
            break;
        case 2:
            qsort(trains, n, sizeof(train_t), cmp_dir);
            break;
        case 3:
            qsort(trains, n, sizeof(train_t), cmp_dist);
            break;
        case 4:
            qsort(trains, n, sizeof(train_t), cmp_speed);
            break;
        default:
            printf("Ошибка: неверное поле сортировки.\n");
            return;
    }
    printf("Сортировка выполнена.\n");
    print_records(trains, n);
}

int input_file(const char *filename, train_t *trains) {
    FILE *f = fopen(filename, "rt");
    int n = 0;
    if (f == NULL && strchr(filename, '/') == NULL && strchr(filename, '\\') == NULL) {
        char path[160];
        snprintf(path, sizeof(path), "data/%s", filename);
        f = fopen(path, "rt");
    }
    if (f == NULL) {
        printf("Ошибка открытия файла %s\n", filename);
        return -1;
    }
    while (n < MAX_RECORDS &&
           fscanf(f, "%d %d %d %d %d %63s %lf",
                  &trains[n].num,
                  &trains[n].h_otb, &trains[n].m_otb,
                  &trains[n].h_prib, &trains[n].m_prib,
                  trains[n].direction, &trains[n].distance) == 7) {
        n++;
    }
    fclose(f);
    return n;
}

int output_file(const char *filename, const train_t *trains, int n) {
    FILE *f = fopen(filename, "wt");
    int i;
    if (f == NULL) {
        printf("Ошибка создания файла %s\n", filename);
        return -1;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%d %02d %02d %02d %02d %s %.2f\n",
                trains[i].num,
                trains[i].h_otb, trains[i].m_otb,
                trains[i].h_prib, trains[i].m_prib,
                trains[i].direction, trains[i].distance);
    }
    fclose(f);
    return 1;
}
