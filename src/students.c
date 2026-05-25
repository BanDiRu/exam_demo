#include "students.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

// ============ VECTOR ============
void vector_init(Vector* vec) {
    vec->size = 0;
    vec->capacity = 4;
    vec->data = (Student*)malloc(vec->capacity * sizeof(Student));
    if (!vec->data) {
        printf("Память кончилась под вектор!\n");
        exit(1);
    }
}

void vector_push(Vector* vec, Student s) {
    if (vec->size >= vec->capacity) {
        vec->capacity *= 2;
        vec->data = (Student*)realloc(vec->data, vec->capacity * sizeof(Student));
        if (!vec->data) {
            printf("Память кончилась при расширении!\n");
            exit(1);
        }
        printf("  [ок, расширил вектор до %d]\n", vec->capacity);
    }
    vec->data[vec->size] = s;
    vec->size++;
}

void vector_free(Vector* vec) {
    free(vec->data);
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
}

// ============ STACK ============
void stack_init(Stack* stack) {
    stack->top = NULL;
    stack->size = 0;
}

void stack_push(Stack* stack, Student s) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        printf("Память под узел стека не дали!\n");
        exit(1);
    }
    new_node->student = s;
    new_node->next = stack->top;
    stack->top = new_node;
    stack->size++;
}

int stack_pop(Stack* stack, Student* out) {
    if (stack->top == NULL) return 0;
    Node* temp = stack->top;
    *out = temp->student;
    stack->top = temp->next;
    free(temp);
    stack->size--;
    return 1;
}

void stack_free(Stack* stack) {
    Student dummy;
    while (stack_pop(stack, &dummy)) {}
}

int stack_is_empty(Stack* stack) {
    return stack->top == NULL;
}

// ============ НИЗКОУРОВНЕВАЯ ЗАПИСЬ: open+write ============
void write_all_to_file(const char* filename, Student* arr, int count) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        printf("Не могу открыть %s на запись: %s\n", filename, strerror(errno));
        return;
    }
    ssize_t total = count * sizeof(Student);
    ssize_t written = write(fd, arr, total);
    if (written < 0) {
        printf("Ошибка записи в %s: %s\n", filename, strerror(errno));
    } else if (written != total) {
        printf("Записал только %zd из %zd байт, странно.\n", written, total);
    } else {
        printf("Ок, %d студентов улетело в %s\n", count, filename);
    }
    close(fd);
}

// ============ НИЗКОУРОВНЕВОЕ ЧТЕНИЕ: open+read ============
int read_all_from_file(const char* filename, Student** arr) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        printf("%s нет или не открыть: %s\n", filename, strerror(errno));
        *arr = NULL;
        return 0;
    }
    off_t size = lseek(fd, 0, SEEK_END);
    if (size < 0) {
        printf("lseek сломался: %s\n", strerror(errno));
        close(fd);
        *arr = NULL;
        return 0;
    }
    int count = size / sizeof(Student);
    lseek(fd, 0, SEEK_SET);
    
    *arr = (Student*)malloc(size);
    if (!*arr) {
        printf("malloc не дал памяти!\n");
        close(fd);
        return 0;
    }
    ssize_t bytes = read(fd, *arr, size);
    if (bytes < 0) {
        printf("Ошибка чтения: %s\n", strerror(errno));
        free(*arr);
        *arr = NULL;
        close(fd);
        return 0;
    }
    printf("Считал %zd байт (%d студентов) из %s\n", bytes, count, filename);
    close(fd);
    return count;
}

// ============ УДАЛЕНИЕ: unlink ============
void delete_file(const char* filename) {
    if (unlink(filename) == 0) {
        printf("Файл %s — всё, удалил.\n", filename);
    } else {
        printf("Удалить не вышло: %s\n", strerror(errno));
    }
}

// ============ РЕДАКТИРОВАНИЕ: open+read+lseek+write ============
void edit_student_in_file(const char* filename, int id, Student new_data) {
    int fd = open(filename, O_RDWR);
    if (fd < 0) {
        printf("Не открыть %s для правки: %s\n", filename, strerror(errno));
        return;
    }
    Student s;
    ssize_t bytes;
    int found = 0;
    while ((bytes = read(fd, &s, sizeof(Student))) == sizeof(Student)) {
        if (s.id == id) {
            lseek(fd, -((off_t)sizeof(Student)), SEEK_CUR);
            write(fd, &new_data, sizeof(Student));
            found = 1;
            break;
        }
    }
    close(fd);
    if (found) {
        printf("Студент id=%d переписан.\n", id);
    } else {
        printf("Студента с id=%d нет в файле.\n", id);
    }
}

// ============ ПОИСК: open+read ============
int search_by_id(const char* filename, int id, Student* out) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) return 0;
    Student s;
    ssize_t bytes;
    while ((bytes = read(fd, &s, sizeof(Student))) == sizeof(Student)) {
        if (s.id == id) {
            *out = s;
            close(fd);
            return 1;
        }
    }
    close(fd);
    return 0;
}

// ============ ДОБАВЛЕНИЕ: open+write в конец ============
void add_student_to_file(const char* filename, Student s) {
    int fd = open(filename, O_WRONLY | O_APPEND);
    if (fd < 0) {
        printf("Не могу открыть %s на добавление: %s\n", filename, strerror(errno));
        return;
    }
    write(fd, &s, sizeof(Student));
    close(fd);
    printf("Закинул '%s' в %s\n", s.name, filename);
}

// ============ ФУНКЦИИ СРАВНЕНИЯ ============
int compare_by_score_desc(Student a, Student b) {
    return b.score - a.score;
}

int compare_by_name_asc(Student a, Student b) {
    return strcmp(a.name, b.name);
}

// ============ СОРТИРОВКА ============
void sort_students(Student* arr, int count, CompareFunc cmp) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (cmp(arr[j], arr[j+1]) > 0) {
                Student temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}
