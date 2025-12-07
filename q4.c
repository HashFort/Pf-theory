#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct book {
    char id[100];
    int popularity;
    int c; 
};
int search22(int valid, struct book detail[], const char search[]) {
    for (int h = 0; h < valid; h++) {
        if (strcmp(search, detail[h].id) == 0) {
            return h;
        }
    }
    return -1;
}

void remove1(int *valid, struct book detail[]) {
    int i = -1;
    for (int j = 0; j < *valid; j++) {
        if (detail[j].c == 0) {
            i = j;
            break;
        }
    }
    if (i == -1) i = 0; 
    for (int j = i; j < *valid - 1; j++) {
        detail[j] = detail[j + 1];
    }
    (*valid)--;
    printf("\nOne Book removed to make space in shelf!\n");
}

int main() {
    int capacity, Q, choose, valid = 0, pop, result;
    char id1[100], search[100];

    printf("Enter the Capacity of the Books on the shelf: ");
    if (scanf("%d", &capacity) != 1 || capacity <= 0) {
        printf("Invalid capacity!\n");
        return 1;
    }

    printf("Enter Number of Operations: ");
    if (scanf("%d", &Q) != 1 || Q <= 0) {
        printf("Invalid number of operations!\n");
        return 1;
    }

    struct book detail[capacity];
    for (int i = 0; i < capacity; i++) detail[i].c = 0;
    while (getchar() != '\n'); 

    for (int i = 0; i < Q; i++) {
        printf("\nPress 1 to add a book or 2 to access it: ");
        if (scanf("%d", &choose) != 1) {
            printf("Invalid choice!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (choose == 1) {
            printf("Enter the Id of the book: ");
            fgets(id1, 100, stdin);
            id1[strcspn(id1, "\n")] = '\0';

            printf("Enter the Popularity of the book: ");
            if (scanf("%d", &pop) != 1) {
                printf("Invalid popularity!\n");
                while (getchar() != '\n');
                continue;
            }
            while (getchar() != '\n');

            int index = search22(valid, detail, id1);
            if (index != -1) {
                detail[index].popularity += 3;
                detail[index].c = 1;
            } else {
                if (valid == capacity) remove1(&valid, detail);
                strcpy(detail[valid].id, id1);
                detail[valid].popularity = pop;
                detail[valid].c = 1;
                valid++;
            }
        } else if (choose == 2) {
            printf("Enter the ID of the book you want to access: ");
            fgets(search, 100, stdin);
            search[strcspn(search, "\n")] = '\0';

            result = search22(valid, detail, search);
            if (result != -1) {
                printf("Book ID: %s\nPopularity: %d\n", detail[result].id, detail[result].popularity);
                for (int x = 0; x < valid; x++) detail[x].c = 0;
                detail[result].c = 1;
            } else {
                printf("BOOK NOT FOUND\n");
            }
        } else {
            printf("Invalid option!\n");
        }
    }

    return 0;
}
