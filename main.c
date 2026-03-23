#include "vector.h"
#include "dynamic_array.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>

void run_all_tests(void);

// Функции ручного ввода
static void manual_mode(void)
{
    int type_choice, length;
    const FieldInfo *type = NULL;

    printf("\n--- РУЧНОЙ РЕЖИМ ---\n");
    printf("Выберите тип данных:\n");
    printf("1. int\n");
    printf("2. double\n");
    printf("3. complex\n");
    printf("Ваш выбор: ");
    scanf("%d", &type_choice);

    switch (type_choice)
    {
    case 1:
        type = getIntFieldInfo();
        break;
    case 2:
        type = getDoubleFieldInfo();
        break;
    case 3:
        type = getComplexFieldInfo();
        break;
    default:
        printf("Неверный выбор!\n");
        return;
    }

    printf("Введите размерность векторов: ");
    scanf("%d", &length);
    if (length <= 0)
    {
        printf("Размерность должна быть положительной!\n");
        return;
    }

    Vector *a = createVector(type, length);
    Vector *b = createVector(type, length);

    if (!a || !b)
    {
        printf("Ошибка создания векторов!\n");
        if (a)
            deleteVector(a);
        if (b)
            deleteVector(b);
        return;
    }

    printf("\nВвод первого вектора:\n");
    inputVector(a);
    printf("Первый вектор: ");
    printVector(a);

    printf("\nВвод второго вектора:\n");
    inputVector(b);
    printf("Второй вектор: ");
    printVector(b);

    printf("\n--- Результаты операций ---\n");

    // Сложение
    Vector *sum = vectorAdd(a, b);
    if (sum)
    {
        printf("Сумма векторов: ");
        printVector(sum);
        deleteVector(sum);
    }

    // Скалярное произведение
    void *sp = scalarProduct(a, b);
    if (sp)
    {
        printf("Скалярное произведение: ");
        type->print(sp);
        printf("\n");
        free(sp);
    }

    deleteVector(a);
    deleteVector(b);
}

// Главное меню
static void print_menu(void)
{
    printf("------------------------------------\n");
    printf("     ПОЛИМОРФНЫЙ ВЕКТОР\n");
    printf("------------------------------------\n");
    printf("1. Ручной режим (ввод векторов)\n");
    printf("2. Запустить все тесты\n");
    printf("0. Выход\n");
    printf("------------------------------------\n");
    printf("Ваш выбор: ");
}

static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int main(void)
{
    int choice;

    do
    {
        print_menu();
        if (scanf("%d", &choice) != 1)
        {
            clear_input();
            printf("Ошибка ввода. Попробуйте снова.\n");
            continue;
        }
        clear_input();

        switch (choice)
        {
        case 1:
            manual_mode();
            break;
        case 2:
            run_all_tests();
            break;
        case 0:
            printf("Выход из программы...\n");
            break;
        default:
            printf("Неверный выбор. Попробуйте снова.\n");
        }
    } while (choice != 0);

    return 0;
}
