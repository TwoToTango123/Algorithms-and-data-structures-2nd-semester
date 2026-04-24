#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 6
#define MAX_LINE_LEN 256

typedef struct Node {
	char key[MAX_KEY_LEN + 1];
	double value;
	int height;
	struct Node *left;
	struct Node *right;
} Node;

typedef enum {
	INSERT_OK,
	INSERT_EXISTS,
	INSERT_NO_MEMORY
} InsertStatus;

typedef enum {
	DELETE_OK,
	DELETE_NOT_FOUND
} DeleteStatus;

static int max_int(int a, int b) {
	return (a > b) ? a : b;
}

static int height(Node *node) {
	return node ? node->height : 0;
}

static void update_height(Node *node) {
	if (node) {
		node->height = 1 + max_int(height(node->left), height(node->right));
	}
}

static int balance_factor(Node *node) {
	return node ? height(node->left) - height(node->right) : 0;
}

static Node *rotate_right(Node *y) {
	Node *x = y->left;
	Node *t2 = x->right;

	x->right = y;
	y->left = t2;

	update_height(y);
	update_height(x);
	return x;
}

static Node *rotate_left(Node *x) {
	Node *y = x->right;
	Node *t2 = y->left;

	y->left = x;
	x->right = t2;

	update_height(x);
	update_height(y);
	return y;
}

static Node *rebalance(Node *node) {
	int bf;
	if (!node) {
		return NULL;
	}

	update_height(node);
	bf = balance_factor(node);

	if (bf > 1) {
		if (balance_factor(node->left) < 0) {
			node->left = rotate_left(node->left);
		}
		return rotate_right(node);
	}

	if (bf < -1) {
		if (balance_factor(node->right) > 0) {
			node->right = rotate_right(node->right);
		}
		return rotate_left(node);
	}

	return node;
}

static int is_valid_key(const char *key) {
	size_t i;
	size_t len = strlen(key);
	if (len == 0 || len > MAX_KEY_LEN) {
		return 0;
	}
	for (i = 0; i < len; ++i) {
		if (!isalpha((unsigned char)key[i])) {
			return 0;
		}
	}
	return 1;
}

static Node *create_node(const char *key, double value) {
	Node *node = (Node *)malloc(sizeof(Node));
	if (!node) {
		return NULL;
	}
	strcpy(node->key, key);
	node->value = value;
	node->height = 1;
	node->left = NULL;
	node->right = NULL;
	return node;
}

static Node *insert_node(Node *root, const char *key, double value, InsertStatus *status) {
	int cmp;
	if (!root) {
		Node *new_node = create_node(key, value);
		if (!new_node) {
			*status = INSERT_NO_MEMORY;
			return NULL;
		}
		*status = INSERT_OK;
		return new_node;
	}

	cmp = strcmp(key, root->key);
	if (cmp < 0) {
		root->left = insert_node(root->left, key, value, status);
	} else if (cmp > 0) {
		root->right = insert_node(root->right, key, value, status);
	} else {
		*status = INSERT_EXISTS;
		return root;
	}

	if (*status == INSERT_OK) {
		root = rebalance(root);
	}
	return root;
}

static Node *find_min(Node *node) {
	while (node && node->left) {
		node = node->left;
	}
	return node;
}

static Node *delete_node(Node *root, const char *key, DeleteStatus *status) {
	int cmp;
	if (!root) {
		*status = DELETE_NOT_FOUND;
		return NULL;
	}

	cmp = strcmp(key, root->key);
	if (cmp < 0) {
		root->left = delete_node(root->left, key, status);
	} else if (cmp > 0) {
		root->right = delete_node(root->right, key, status);
	} else {
		Node *tmp;
		*status = DELETE_OK;

		if (!root->left || !root->right) {
			tmp = root->left ? root->left : root->right;
			free(root);
			return tmp;
		}

		tmp = find_min(root->right);
		strcpy(root->key, tmp->key);
		root->value = tmp->value;
		root->right = delete_node(root->right, tmp->key, status);
	}

	if (*status == DELETE_OK) {
		root = rebalance(root);
	}
	return root;
}

static Node *find_node(Node *root, const char *key) {
	while (root) {
		int cmp = strcmp(key, root->key);
		if (cmp < 0) {
			root = root->left;
		} else if (cmp > 0) {
			root = root->right;
		} else {
			return root;
		}
	}
	return NULL;
}

static void print_indent(FILE *out, int depth) {
	int i;
	for (i = 0; i < depth; ++i) {
		fputs("    ", out);
	}
}

static void print_tree_recursive(Node *root, FILE *out, int depth) {
	if (!root) {
		return;
	}

	print_tree_recursive(root->right, out, depth + 1);
	print_indent(out, depth);
	fprintf(out, "%s: %.10g (h=%d, bf=%d)\n", root->key, root->value, root->height, balance_factor(root));
	print_tree_recursive(root->left, out, depth + 1);
}

static void print_tree(Node *root, FILE *out) {
	if (!root) {
		fputs("<empty>\n", out);
		return;
	}
	print_tree_recursive(root, out, 0);
}

static void free_tree(Node *root) {
	if (!root) {
		return;
	}
	free_tree(root->left);
	free_tree(root->right);
	free(root);
}

static void trim_newline(char *line) {
	size_t len = strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
		line[--len] = '\0';
	}
}

int main(int argc, char *argv[]) {
	FILE *in;
	FILE *out;
	char line[MAX_LINE_LEN];
	Node *root = NULL;

	if (argc < 3) {
		printf("Использование: %s <input_file> <output_file>\n", argv[0]);
		return 1;
	}

	in = fopen(argv[1], "r");
	if (!in) {
		perror("Не удалось открыть входной файл");
		return 1;
	}

	out = fopen(argv[2], "w");
	if (!out) {
		perror("Не удалось открыть выходной файл");
		fclose(in);
		return 1;
	}

	while (fgets(line, sizeof(line), in)) {
		char original[MAX_LINE_LEN];
		int op = 0;
		strcpy(original, line);
		trim_newline(original);

		if (original[0] == '\0') {
			continue;
		}

		fprintf(out, "%s\n", original);

		if (sscanf(original, " %d", &op) != 1) {
			fprintf(out, "Ошибка: не удалось распознать команду.\n\n");
			continue;
		}

		if (op == 1) {
			char key[64];
			char extra[64];
			double value;
			int parsed = sscanf(original, " %d %63s %lf %63s", &op, key, &value, extra);
			if (parsed != 3) {
				fprintf(out, "Ошибка: формат команды 1: 1 <key> <value>.\n\n");
				continue;
			}

			if (!is_valid_key(key)) {
				fprintf(out, "Ошибка: некорректный ключ. Нужны латинские буквы, длина 1..6.\n\n");
				continue;
			}

			{
				InsertStatus status = INSERT_OK;
				Node *new_root = insert_node(root, key, value, &status);
				if (status == INSERT_NO_MEMORY) {
					fprintf(out, "Ошибка: недостаточно памяти для вставки.\n\n");
					free_tree(root);
					fclose(in);
					fclose(out);
					return 1;
				}
				if (new_root) {
					root = new_root;
				}

				if (status == INSERT_OK) {
					fprintf(out, "OK: узел добавлен.\n\n");
				} else if (status == INSERT_EXISTS) {
					fprintf(out, "Ошибка: ключ уже существует.\n\n");
				}
			}
		} else if (op == 2) {
			char key[64];
			char extra[64];
			int parsed = sscanf(original, " %d %63s %63s", &op, key, extra);
			if (parsed != 2) {
				fprintf(out, "Ошибка: формат команды 2: 2 <key>.\n\n");
				continue;
			}

			if (!is_valid_key(key)) {
				fprintf(out, "Ошибка: некорректный ключ. Нужны латинские буквы, длина 1..6.\n\n");
				continue;
			}

			{
				DeleteStatus status = DELETE_OK;
				root = delete_node(root, key, &status);
				if (status == DELETE_OK) {
					fprintf(out, "OK: узел удален.\n\n");
				} else {
					fprintf(out, "Ошибка: ключ не найден.\n\n");
				}
			}
		} else if (op == 3) {
			char extra[64];
			int parsed = sscanf(original, " %d %63s", &op, extra);
			if (parsed != 1) {
				fprintf(out, "Ошибка: формат команды 3: 3\n\n");
				continue;
			}

			fprintf(out, "TREE:\n");
			print_tree(root, out);
			fprintf(out, "\n");
		} else if (op == 4) {
			char key[64];
			char extra[64];
			Node *found;
			int parsed = sscanf(original, " %d %63s %63s", &op, key, extra);
			if (parsed != 2) {
				fprintf(out, "Ошибка: формат команды 4: 4 <key>.\n\n");
				continue;
			}

			if (!is_valid_key(key)) {
				fprintf(out, "Ошибка: некорректный ключ. Нужны латинские буквы, длина 1..6.\n\n");
				continue;
			}

			found = find_node(root, key);
			if (found) {
				fprintf(out, "FOUND: %.10g\n\n", found->value);
			} else {
				fprintf(out, "NOT FOUND\n\n");
			}
		} else {
			fprintf(out, "Ошибка: неизвестный номер операции %d.\n\n", op);
		}
	}

	free_tree(root);
	fclose(in);
	fclose(out);
	return 0;
}
