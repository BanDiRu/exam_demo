#ifndef STUDENTS_H
#define STUDENTS_H

typedef struct {
    int id;
    char name[50];
    int score;
} Student;

typedef struct {
    Student* data;
    int size;
    int capacity;
} Vector;

typedef struct Node {
    Student student;
    struct Node* next;
} Node;

typedef struct {
    Node* top;
    int size;
} Stack;

void vector_init(Vector* vec);
void vector_push(Vector* vec, Student s);
void vector_free(Vector* vec);

void stack_init(Stack* stack);
void stack_push(Stack* stack, Student s);
int  stack_pop(Stack* stack, Student* out);
void stack_free(Stack* stack);
int  stack_is_empty(Stack* stack);

// Все функции теперь на низкоуровневых open/read/write/close
void write_all_to_file(const char* filename, Student* arr, int count);
int  read_all_from_file(const char* filename, Student** arr);
void delete_file(const char* filename);
void edit_student_in_file(const char* filename, int id, Student new_data);
int  search_by_id(const char* filename, int id, Student* out);
void add_student_to_file(const char* filename, Student s);

typedef int (*CompareFunc)(Student, Student);
int compare_by_score_desc(Student a, Student b);
int compare_by_name_asc(Student a, Student b);
void sort_students(Student* arr, int count, CompareFunc cmp);

#endif
