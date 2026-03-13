#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void insert(Node **root, int value) {
    if (*root == NULL) {
        *root = createNode(value);
    } else {
        if (value < (*root)->data) {
            insert(&((*root)->left), value);
        } else if (value > (*root)->data) {
            insert(&((*root)->right), value);
        } else {
            printf("Узел со значением %d уже существует (дубликаты не добавляются)\n", value);
        }
    }
}

void printTree(Node *root, int level) {
    if (root == NULL) return;

    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    
    printf("%d\n", root->data);

    printTree(root->left, level + 1);
    printTree(root->right, level + 1);
}

Node* findMin(Node *root) {
    Node *current = root;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

void deleteNode(Node **root, int value) {
    if (*root == NULL) {
        printf("Узел %d не найден в дереве.\n", value);
        return;
    }

    if (value < (*root)->data) {
        deleteNode(&((*root)->left), value);
    } else if (value > (*root)->data) {
        deleteNode(&((*root)->right), value);
    } else {
        Node *temp = *root;

        if ((*root)->left == NULL) {
            *root = (*root)->right;
            free(temp);
        } else if ((*root)->right == NULL) {
            *root = (*root)->left;
            free(temp);
        } 
        else {
            Node *successor = findMin((*root)->right);
            (*root)->data = successor->data;
            deleteNode(&((*root)->right), successor->data);
        }
    }
}

int getTreeDepth(Node *root) {
    if (root == NULL) {
        return 0;
    }
    
    int leftDepth = getTreeDepth(root->left);
    int rightDepth = getTreeDepth(root->right);

    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}

void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void showMenu() {
    printf("\n МЕНЮ \n");
    printf("1. Добавить узел\n");
    printf("2. Визуализировать дерево\n");
    printf("3. Удалить узел\n");
    printf("4. Вычислить глубину дерева (Вариант 21)\n");
    printf("5. Выход\n");
    printf("Выберите действие: ");
}

int main() {
    Node *root = NULL;
    int choice;
    int value;

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("Некорректный ввод\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Введите значение для добавления: ");
                scanf("%d", &value);
                insert(&root, value);
                printf("Узел добавлен\n");
                break;

            case 2:
                if (root == NULL) {
                    printf("Дерево пусто\n");
                } else {
                    printf("Структура дерева (отступ зависит от глубины):\n");
                    printTree(root, 0);
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Дерево пусто, нечего удалять\n");
                } else {
                    printf("Введите значение узла для удаления: ");
                    if (scanf("%d", &value) == 1) {
                        deleteNode(&root, value);
                    } else {
                        printf("Ошибка ввода.\n");
                        while(getchar() != '\n');
                    }
                }
                break;

            case 4:
                if (root == NULL) {
                    printf("Дерево пусто.Глубина: 0\n");
                } else {
                    int depth = getTreeDepth(root);
                    printf("Глубина двоичного дерева: %d\n", depth);
                }
                break;

            case 5:
                printf("Завершение работы\n");
                break;

            default:
                printf("Неверный номер пункта меню\n");
        }
    } while (choice != 5);

    freeTree(root);
    return 0;
}