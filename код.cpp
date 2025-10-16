#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <Windows.h>

struct node {
    char inf[256];
    unsigned long long int priority;
    struct node* next;
};

struct node* head = NULL, * last = NULL;

struct node* get_struct(void) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (p == NULL) {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }
    printf("Введите название объекта: \n");
    scanf_s("%s", p->inf, (unsigned)_countof(p->inf));
    p->next = NULL;
    return p;
}

void spstore(unsigned long long priority) {
    struct node* p = get_struct();
    p->priority = priority;

    if (head == NULL || head->priority < priority) {
        p->next = head;
        head = p;
        if (last == NULL) last = p;
    }
    else {
        struct node* current = head;
        while (current->next != NULL && current->next->priority >= priority) {
            current = current->next;
        }
        p->next = current->next;
        current->next = p;
        if (p->next == NULL) last = p;
    }
}

void review(void) {
    struct node* struc = head;
    if (head == NULL) {
        printf("Список пуст\n");
        return;
    }
    while (struc) {
        printf("Имя - %s, Приоритет - %llu\n", struc->inf, struc->priority);
        struc = struc->next;
    }
}

void modify_element(char* name) {
    struct node* struc = head;
    int flag = 0;
    char new_info[256];

    if (head == NULL) {
        printf("Список пуст\n");
        return;
    }

    printf("Введите новое значение для изменения: ");
    scanf_s("%s", new_info, (unsigned)_countof(new_info));

    while (struc) {
        if (strcmp(name, struc->inf) == 0) {
            flag = 1;
            strcpy_s(struc->inf, sizeof(struc->inf), new_info);
            printf("Элемент изменен\n");
        }
        struc = struc->next;
    }

    if (flag == 0) {
        printf("Элемент не найден\n");
    }
}

void enqueue(void) {
    struct node* p = get_struct();
    p->priority = 0;
    if (head == NULL) {
        head = p;
        last = p;
    }
    else {
        last->next = p;
        last = p;
    }
}

struct node* dequeue(void) {
    if (head == NULL) {
        printf("Очередь пуста\n");
        return NULL;
    }
    struct node* temp = head;
    head = head->next;
    if (head == NULL) last = NULL;
    return temp;
}

void push(void) {
    struct node* p = get_struct();
    p->priority = 0;
    p->next = head;
    head = p;
    if (last == NULL) last = p;
}

struct node* pop(void) {
    if (head == NULL) {
        printf("Стек пуст\n");
        return NULL;
    }
    struct node* temp = head;
    head = head->next;
    if (head == NULL) last = NULL;
    return temp;
}

void free_list(void) {
    struct node* current = head;
    struct node* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
    last = NULL;
}

int main() {
    int choice;
    unsigned long long priority;
    char name[256];
    struct node* removed;

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    while (1) {
        printf("\nВыберите действие:\n");
        printf("1. Просмотреть приоритетную очередь\n");
        printf("2. Добавить элемент в приоритетную очередь\n");
        printf("3. Добавить элемент в очередь\n");
        printf("4. Изменить элемент из очереди\n");
        printf("5. Удалить элемент из очереди\n");
        printf("6. Добавить элемент в стек\n");
        printf("7. Удалить элемент из стека\n");
        printf("0. Выход из программы\n");
        scanf_s("%d", &choice);

        switch (choice) {
        case 1:
            review();
            break;
        case 2:
            printf("Введите приоритет элемента: ");
            scanf_s("%llu", &priority);
            spstore(priority);
            break;
        case 3:
            enqueue();
            break;
        case 4:
            printf("Введите имя элемента для изменения: ");
            scanf_s("%s", name, (unsigned)_countof(name));
            modify_element(name);
            break;
        case 5:
            removed = dequeue();
            if (removed) {
                printf("Удален элемент из очереди: %s\n", removed->inf);
                free(removed);
            }
            break;
        case 6:
            push();
            break;
        case 7:
            removed = pop();
            if (removed) {
                printf("Удален элемент из стека: %s\n", removed->inf);
                free(removed);
            }
            break;
        case 0:
            free_list();
            _getch();
            return 0;
        default:
            printf("Неверный выбор\n");
            break;
        }
    }

    return 0;
}
