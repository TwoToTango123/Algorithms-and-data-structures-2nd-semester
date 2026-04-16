#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_TOKENS 1024

typedef enum {
	TOK_ATOM,
	TOK_OP,
	TOK_LPAREN,
	TOK_RPAREN
} TokenType;

typedef struct {
	TokenType type;
	char text[64];
	char op;
} Token;

typedef struct Node {
	char op;
	char *value;
	struct Node *left;
	struct Node *right;
} Node;

char *dup_text(const char *s) {
	size_t n = strlen(s) + 1;
	char *out = (char *)malloc(n);
	if (out != NULL) {
		memcpy(out, s, n);
	}
	return out;
}

Node *new_value(const char *v) {
	Node *node = (Node *)calloc(1, sizeof(Node));
	if (node == NULL) {
		return NULL;
	}
	node->value = dup_text(v);
	if (node->value == NULL) {
		free(node);
		return NULL;
	}
	return node;
}

Node *new_op(char op, Node *left, Node *right) {
	Node *node = (Node *)calloc(1, sizeof(Node));
	if (node == NULL) {
		return NULL;
	}
	node->op = op;
	node->left = left;
	node->right = right;
	return node;
}

void free_tree(Node *node) {
	if (node == NULL) {
		return;
	}
	free_tree(node->left);
	free_tree(node->right);
	free(node->value);
	free(node);
}

int is_op(char c) {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

int prec(char op) {
	if (op == '~') {
		return 3;
	}
	if (op == '*' || op == '/') {
		return 2;
	}
	if (op == '+' || op == '-') {
		return 1;
	}
	return 0;
}

int tokenize(const char *s, Token *toks, int *n) {
	int k = 0;
	for (size_t i = 0; s[i] != '\0' && s[i] != '\n';) {
		if (k >= MAX_TOKENS) {
			fprintf(stderr, "Неправильный ввод\n");
			return 0;
		}
		if (isspace((unsigned char)s[i])) {
			i++;
			continue;
		}
		if (isalnum((unsigned char)s[i]) || s[i] == '_') {
			size_t start = i;
			i++;
			while (isalnum((unsigned char)s[i]) || s[i] == '_') {
				i++;
			}
			size_t len = i - start;
			if (len >= sizeof(toks[k].text)) {
				fprintf(stderr, "Неправильный ввод\n");
				return 0;
			}
			toks[k].type = TOK_ATOM;
			memcpy(toks[k].text, s + start, len);
			toks[k].text[len] = '\0';
			k++;
			continue;
		}
		if (is_op(s[i])) {
			toks[k].type = TOK_OP;
			toks[k].op = s[i];
			toks[k].text[0] = s[i];
			toks[k].text[1] = '\0';
			k++;
			i++;
			continue;
		}
		if (s[i] == '(') {
			toks[k].type = TOK_LPAREN;
			toks[k++].op = '(';
			i++;
			continue;
		}
		if (s[i] == ')') {
			toks[k].type = TOK_RPAREN;
			toks[k++].op = ')';
			i++;
			continue;
		}
		fprintf(stderr, "Неправильный ввод\n");
		return 0;
	}
	if (k == 0) {
		fprintf(stderr, "Неправильный ввод\n");
		return 0;
	}
	*n = k;
	return 1;
}

int to_postfix(const Token *in, int in_n, Token *out, int *out_n) {
	Token st[MAX_TOKENS];
	int top = -1, j = 0;
	TokenType prev = TOK_OP;

	for (int i = 0; i < in_n; i++) {
		Token cur = in[i];
		if (cur.type == TOK_ATOM) {
			out[j++] = cur;
			prev = TOK_ATOM;
			continue;
		}
		if (cur.type == TOK_LPAREN) {
			st[++top] = cur;
			prev = TOK_LPAREN;
			continue;
		}
		if (cur.type == TOK_RPAREN) {
			int ok = 0;
			while (top >= 0) {
				Token t = st[top--];
				if (t.type == TOK_LPAREN) {
					ok = 1;
					break;
				}
				out[j++] = t;
			}
			if (!ok) {
				fprintf(stderr, "Неправильный ввод\n");
				return 0;
			}
			prev = TOK_RPAREN;
			continue;
		}
		if (cur.type == TOK_OP) {
			if (cur.op == '-' && (i == 0 || prev == TOK_OP || prev == TOK_LPAREN)) {
				cur.op = '~';
			}
			while (top >= 0 && st[top].type == TOK_OP) {
				int p1 = prec(st[top].op), p2 = prec(cur.op);
				if ((cur.op == '~' && p2 < p1) || (cur.op != '~' && p2 <= p1)) {
					out[j++] = st[top--];
				} else {
					break;
				}
			}
			st[++top] = cur;
			prev = TOK_OP;
		}
	}

	while (top >= 0) {
		if (st[top].type != TOK_OP) {
			fprintf(stderr, "Неправильный ввод\n");
			return 0;
		}
		out[j++] = st[top--];
	}
	*out_n = j;
	return 1;
}

Node *build_tree(const Token *pf, int n) {
	Node *st[MAX_TOKENS];
	int top = -1;

	for (int i = 0; i < n; i++) {
		if (pf[i].type == TOK_ATOM) {
			Node *x = new_value(pf[i].text);
			if (x == NULL) {
				fprintf(stderr, "Неправильный ввод\n");
				return NULL;
			}
			st[++top] = x;
			continue;
		}
		if (pf[i].type == TOK_OP && pf[i].op == '~') {
			if (top < 0) {
				fprintf(stderr, "Неправильный ввод\n");
				return NULL;
			}
			Node *r = st[top--];
			Node *x = new_op('~', NULL, r);
			if (x == NULL) {
				free_tree(r);
				fprintf(stderr, "Неправильный ввод\n");
				return NULL;
			}
			st[++top] = x;
			continue;
		}
		if (pf[i].type == TOK_OP) {
			if (top < 1) {
				fprintf(stderr, "Неправильный ввод\n");
				return NULL;
			}
			Node *r = st[top--], *l = st[top--];
			Node *x = new_op(pf[i].op, l, r);
			if (x == NULL) {
				free_tree(l);
				free_tree(r);
				fprintf(stderr, "Неправильный ввод\n");
				return NULL;
			}
			st[++top] = x;
		}
	}

	if (top != 0) {
		fprintf(stderr, "Неправильный ввод\n");
		while (top >= 0) {
			free_tree(st[top--]);
		}
		return NULL;
	}
	return st[0];
}

void transform(Node *node) {
	if (node == NULL) {
		return;
	}
	transform(node->left);
	transform(node->right);
	if (node->op == '-') {
		Node *neg = new_op('~', NULL, node->right);
		if (neg != NULL) {
			node->op = '+';
			node->right = neg;
		}
	}
}

void print_infix(const Node *node) {
	if (node == NULL) {
		return;
	}
	if (node->value != NULL) {
		printf("%s", node->value);
		return;
	}
	if (node->op == '~') {
		printf("(-");
		print_infix(node->right);
		printf(")");
		return;
	}
	printf("(");
	print_infix(node->left);
	printf(" %c ", node->op);
	print_infix(node->right);
	printf(")");
}

void print_tree(const Node *node, int d) {
	if (node == NULL) {
		return;
	}
	print_tree(node->right, d + 1);
	for (int i = 0; i < d; i++) {
		printf("    ");
	}
	if (node->value != NULL) {
		printf("%s\n", node->value);
	} else if (node->op == '~') {
		printf("~\n");
	} else {
		printf("%c\n", node->op);
	}
	print_tree(node->left, d + 1);
}

int main(void) {
	char input[MAX_INPUT];
	Token tokens[MAX_TOKENS], postfix[MAX_TOKENS];
	int tn = 0, pn = 0;

	printf("Лабораторная 3: a - b -> a + (-b)\n");
	printf("Введите выражение: ");
	if (fgets(input, sizeof(input), stdin) == NULL) {
		fprintf(stderr, "Неправильный ввод\n");
		return 1;
	}

	if (!tokenize(input, tokens, &tn) ||
		!to_postfix(tokens, tn, postfix, &pn)) {
		return 1;
	}

	Node *root = build_tree(postfix, pn);
	if (root == NULL) {
		return 1;
	}

	printf("\nДо:\n");
	print_infix(root);
	printf("\n\nДерево до:\n");
	print_tree(root, 0);

	transform(root);

	printf("\nПосле:\n");
	print_infix(root);
	printf("\n\nДерево после:\n");
	print_tree(root, 0);

	free_tree(root);
	return 0;
}
