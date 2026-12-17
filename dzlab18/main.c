#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "database.h"

void print_menu(void) {
    printf("\nПЕРСОНАЛЬНАЯ БАЗА ДАННЫХ\n");
    printf("1. Загрузить данные из файла\n");
    printf("2. Вывести все записи\n");
    printf("3. Изменить запись\n");
    printf("4. Найти запись\n");
    printf("5. Отсортировать записи\n");
    printf("6. Сохранить данные в новый файл\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}

int main(void) {
    system("chcp 65001 < nul > nul");
    setlocale(LC_ALL, ".UTF-8");
    setlocale(LC_NUMERIC, "C");

    train_t trains[MAX_RECORDS];
    int n = 0;
    int choice = -1;
    char fname[100];

    while (choice != 0) {
        print_menu();
        int res = scanf("%d", &choice);
        if (res == EOF) {
            break;
        }
        if (res != 1) {
            int ch;
            printf("Ошибка ввода!\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            choice = -1;
            continue;
        }
        switch (choice) {
            case 1: {
                int loaded;
                printf("Введите имя файла (например, data/trains.txt): ");
                scanf("%99s", fname);
                loaded = input_file(fname, trains);
                if (loaded >= 0) {
                    n = loaded;
                    printf("Загружено записей: %d\n", n);
                }
                break;
            }
            case 2:
                if (n == 0) {
                    printf("Данные не загружены.\n");
                } else {
                    print_records(trains, n);
                }
                break;
            case 3: {
                int num;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                print_records(trains, n);
                printf("Введите номер записи (1..%d): ", n);
                if (scanf("%d", &num) != 1 || num < 1 || num > n) {
                    while (getchar() != '\n');
                    printf("Ошибка: такой записи не существует.\n");
                } else {
                    edit_record(trains, n, num - 1);
                }
                break;
            }
            case 4: {
                int field;
                train_t *found;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Поиск по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Направление\n");
                printf("Ваш выбор: ");
                if (scanf("%d", &field) != 1) {
                    while (getchar() != '\n');
                    printf("Ошибка ввода.\n");
                    break;
                }
                found = search_record(trains, n, field);
                if (found != NULL) {
                    printf("\nНайдена запись:\n");
                    print_record(found);
                } else {
                    printf("Запись не найдена.\n");
                }
                break;
            }
            case 5: {
                int field;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Сортировать по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Направление\n");
                printf("3. Расстояние\n");
                printf("4. Средняя скорость\n");
                printf("Ваш выбор: ");
                if (scanf("%d", &field) != 1) {
                    while (getchar() != '\n');
                    printf("Ошибка ввода.\n");
                    break;
                }
                sort_records(trains, n, field);
                break;
            }
            case 6:
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Введите имя нового файла: ");
                scanf("%99s", fname);
                if (output_file(fname, trains, n) == 1) {
                    printf("Данные сохранены в файл %s\n", fname);
                }
                break;
            case 0:
                printf("Работа программы завершена.\n");
                break;
            default:
                printf("Неизвестная команда. Выберите пункт от 0 до 6.\n");
                break;
        }
    }
    return 0;
}
