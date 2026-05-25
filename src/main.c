#include "students.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_student(Student s) {
    printf("  [%d] %-20s балл: %d\n", s.id, s.name, s.score);
}

int main() {
    printf("========================================\n");
    printf("         Контрольная точка 3 -4 \n");
    printf("========================================\n\n");

    const char* file = "students.bin";

    // --- 1. ПИШЕМ ФАЙЛ ЦЕЛИКОМ ---
    printf("--- 1. Пишу весь файл (write_all_to_file) ---\n");
    Student data[3] = {
        {1, "Иван Петров", 85},
        {2, "Мария Сидорова", 92},
        {3, "Алексей Иванов", 78}
    };
    write_all_to_file(file, data, 3);
    printf("\n");

    // --- 2. ЧИТАЕМ ВСЁ ---
    printf("--- 2. Читаю весь файл (read_all_from_file) ---\n");
    Student* arr;
    int count = read_all_from_file(file, &arr);
    for (int i = 0; i < count; i++) print_student(arr[i]);
    printf("\n");

    // --- 3. ИЩЕМ ПО ID ---
    printf("--- 3. Поиск по id=2 (search_by_id) ---\n");
    Student s;
    if (search_by_id(file, 2, &s)) {
        printf("Нашёл: "); print_student(s);
    } else printf("Не нашёл.\n");
    printf("\n");

    // --- 4. РЕДАКТИРУЕМ ---
    printf("--- 4. Меняю балл у id=2 на 99 (edit_student_in_file) ---\n");
    Student upd = {2, "Мария Сидорова", 99};
    edit_student_in_file(file, 2, upd);
    count = read_all_from_file(file, &arr);
    for (int i = 0; i < count; i++) print_student(arr[i]);
    printf("\n");

    // --- 5. ДОБАВЛЯЕМ ---
    printf("--- 5. Добавляю ещё одного (add_student_to_file) ---\n");
    Student nu = {4, "Елена Козлова", 88};
    add_student_to_file(file, nu);
    count = read_all_from_file(file, &arr);
    for (int i = 0; i < count; i++) print_student(arr[i]);
    printf("\n");

    // --- 6. ДВЕ СОРТИРОВКИ ---
    printf("--- 6. Сортирую по баллам (пузырёк, убывание) ---\n");
    sort_students(arr, count, compare_by_score_desc);
    for (int i = 0; i < count; i++) print_student(arr[i]);
    printf("  [сортировка 1/2 готова]\n\n");

    printf("--- 6б. Сортирую по имени (пузырёк, алфавит) ---\n");
    sort_students(arr, count, compare_by_name_asc);
    for (int i = 0; i < count; i++) print_student(arr[i]);
    printf("  [сортировка 2/2 готова, +0.5 балла]\n\n");

    // --- 7. ВЕКТОР ---
    printf("--- 7. Вектор (динамический массив, malloc/realloc) ---\n");
    Vector v;
    vector_init(&v);
    for (int i = 0; i < count; i++) vector_push(&v, arr[i]);
    printf("В векторе %d элементов. Кидаю ещё 10 штук:\n", v.size);
    for (int i = 0; i < 10; i++) {
        Student t = {100 + i, "Тестовый", 50 + i};
        vector_push(&v, t);
    }
    printf("Размер: %d, вместимость: %d\n", v.size, v.capacity);
    vector_free(&v);
    free(arr);
    printf("\n");

    // --- 8. СТЕК ---
    printf("--- 8. Стек (список, LIFO) ---\n");
    Stack st;
    stack_init(&st);
    char* names[5] = {"Анна", "Борис", "Виктор", "Галина", "Дмитрий"};
    for (int i = 0; i < 5; i++) {
        Student t = {200 + i, "", 70 + i};
        strcpy(t.name, names[i]);
        stack_push(&st, t);
        printf("  +%s\n", t.name);
    }
    printf("В стеке %d. Вынимаю:\n", st.size);
    Student popped;
    while (stack_pop(&st, &popped)) {
        printf("  -%s (%d)\n", popped.name, popped.score);
    }
    printf("Стек пуст? %s\n", stack_is_empty(&st) ? "ага" : "нет");
    stack_free(&st);
    printf("\n");

    // --- 9. УДАЛЕНИЕ ---
    printf("--- 9. Удаляю файл (unlink) ---\n");
    delete_file(file);
    printf("\n");

    printf("========================================\n");
    printf("Буду честен, я на процентов 80% это сделал\n");
    printf("========================================\n");
    return 0;
}
