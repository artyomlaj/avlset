#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define BUFFER 32

// "\033[31m\033[0m"

typedef struct Point {
    int number;
    struct Point *right;
    struct Point *left;
} Point;

void free_memory(Point *root) {
    if (!root) {
        return;
    }
    free_memory(root -> right);
    free_memory(root -> left);
    free(root);
}

void create_new_point(Point **pointer, int number) {
    *pointer = (Point *)malloc(1 * sizeof(Point));
    if (*pointer == NULL) {
        fprintf(stderr, "\033[31mError: Not enough memory.\033[0m");
        return;
    }
    (*pointer) -> number = number;
    (*pointer) -> right = NULL;
    (*pointer) -> left = NULL;
}

void insert(Point **pointer, int number) {
    if (*pointer == NULL) {
        create_new_point(pointer, number);
        return;
    }
    if (number == ((*pointer) -> number)) {
        return;
    }

    if (number > ((*pointer) -> number)) {
        insert((&(*pointer) ->  right), number);
        return;
    }
    if (number < ((*pointer) -> number)) {
        insert((&(*pointer) ->  left), number);
        return;
    }
}

void exists(Point **pointer, int number) {
    if (*pointer == NULL) {
        fprintf(stdout, "false\n");
        return;
    }
    if (((*pointer) -> number) == number) {
        fprintf(stdout, "true\n");
        return;
    }
    if (number > ((*pointer) -> number)) {
        exists((&(*pointer) ->  right), number);
        return;
    }
    if (number < ((*pointer) -> number)) {
        exists((&(*pointer) ->  left), number);
        return;
    }
}

Point* get_min_point(Point *root) {
    while (root != NULL && (root -> left) != NULL) {
        root = root -> left;
    }
    return root;
}

void delete(Point **pointer, int number) {
    if (*pointer == NULL) {
        return;
    }

    if (number > ((*pointer) -> number)) {
        delete((&(*pointer) ->  right), number);
        return;
    }
    if (number < ((*pointer) -> number)) {
        delete((&(*pointer) ->  left), number);
        return;
    }
    if (number == ((*pointer) -> number)) {

        Point *temporary = *pointer;
        
        if ((*pointer) -> right == NULL) {
            *pointer = (*pointer) -> left;
            free(temporary);
            return;
        }
        if ((*pointer) -> left == NULL) {
            *pointer = (*pointer) -> right;
            free(temporary);
            return;
        }

        Point *min_point = get_min_point((*pointer) -> right);
            
        if (min_point == NULL) {
            free(temporary);
            *pointer = NULL;
            return;
        }

        (*pointer) -> number = min_point -> number;
        delete((&(*pointer) -> right), min_point -> number);
        return;
        
    }
}

int prev(Point *root, int number) {

    int result = -1;
    Point *pointer = root;

    while (pointer != NULL) {
        if ((pointer -> number) < number) {
            result = pointer -> number;
            pointer = pointer -> right;
        } else {
            pointer = pointer -> left;
        }
    }

    return result;
}

int next(Point *root, int number) {

    int result = -1;
    Point *pointer = root;

    while (pointer != NULL) {
        if ((pointer -> number) > number) {
            result = pointer -> number;
            pointer = pointer -> left;
        } else {
            pointer = pointer -> right;
        }
    }

    return result;
}

/*
void logs(Point *root) {
    if (!root) {
        return;
    }
    logs(root -> right);
    logs(root -> left);
    printf("%d\n", root -> number);
}
*/

int main(int argc, char *argv[]) {

    Point *root = NULL;

    char buffer[BUFFER];

    if (argc != 2) {
        fprintf(stderr, "\033[31mError: Expected 2 arguments!\033[0m");
        return 2;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "\033[31mError: Couldn't open the file!\033[0m");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {

        int length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }

        char command[2][BUFFER];

        int command_number = 0;
        char *token;
        token = strtok(buffer, " ");
        while (token != NULL) {
            strcpy(command[command_number], token);
            command_number++;
            token = strtok(NULL, " ");
        }


        if (strcmp(command[0], "INSERT") == 0) {
            insert(&root, atoi(command[1]));
        }
        if (strcmp(command[0], "EXISTS") == 0) {
            exists(&root, atoi(command[1]));
        }
        if (strcmp(command[0], "DELETE") == 0) {
            delete(&root, atoi(command[1]));
        }
        if (strcmp(command[0], "PREV") == 0) {
            int result = prev(root, atoi(command[1]));
            if (result == -1) {
                printf("none\n");
            } else {
                printf("%d\n", result);
            }
        }
        if (strcmp(command[0], "NEXT") == 0) {
            int result = next(root, atoi(command[1]));
            if (result == -1) {
                printf("none\n");
            } else {
                printf("%d\n", result);
            }
        }
    }

    // logs(root);
    free_memory(root);
    fclose(file);

    return 0;
}
