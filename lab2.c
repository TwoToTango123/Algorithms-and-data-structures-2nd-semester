#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>

#define MAX_N 200
#define KEY_SIZE 64
#define DATA_SIZE 256

static void cut_newline(char *s) {
	size_t len = strlen(s);
	if (len > 0 && s[len - 1] == '\n') {
		s[len - 1] = '\0';
	}
}

static void copy_table(char dst_keys[][KEY_SIZE], char dst_data[][DATA_SIZE],
					   char src_keys[][KEY_SIZE], char src_data[][DATA_SIZE], int n) {
	int i;
	for (i = 0; i < n; i++) {
		strcpy(dst_keys[i], src_keys[i]);
		strcpy(dst_data[i], src_data[i]);
	}
}

static void print_table(const char *title, char keys[][KEY_SIZE], char data[][DATA_SIZE], int n) {
	int i;
	printf("\n%s\n", title);
	printf("-----------------------------------------------\n");
	printf("  # | %-20s | %s\n", "key", "data");
	printf("-----------------------------------------------\n");
	for (i = 0; i < n; i++) {
		printf("%3d | %-20s | %s\n", i, keys[i], data[i]);
	}
	printf("-----------------------------------------------\n");
}

static int key_compare(const char *a, const char *b) {
	while (*a != '\0' && *b != '\0') {
		if (isdigit((unsigned char)*a) && isdigit((unsigned char)*b)) {
			unsigned long long na = 0;
			unsigned long long nb = 0;

			while (*a == '0') {
				a++;
			}
			while (*b == '0') {
				b++;
			}

			while (isdigit((unsigned char)*a)) {
				na = na * 10 + (unsigned long long)(*a - '0');
				a++;
			}
			while (isdigit((unsigned char)*b)) {
				nb = nb * 10 + (unsigned long long)(*b - '0');
				b++;
			}

			if (na < nb) {
				return -1;
			}
			if (na > nb) {
				return 1;
			}
			continue;
		}

		if ((unsigned char)*a < (unsigned char)*b) {
			return -1;
		}
		if ((unsigned char)*a > (unsigned char)*b) {
			return 1;
		}

		a++;
		b++;
	}

	if (*a == '\0' && *b == '\0') {
		return 0;
	}
	return (*a == '\0') ? -1 : 1;
}

static void insertion_sort(char keys[][KEY_SIZE], char data[][DATA_SIZE], int n) {
	for (int i = 1; i < n; i++) {
		char key_tmp[KEY_SIZE];
		char data_tmp[DATA_SIZE];
		int j = i - 1;

		strcpy(key_tmp, keys[i]);
		strcpy(data_tmp, data[i]);

		while (j >= 0 && key_compare(keys[j], key_tmp) > 0) { //key_tmp - самый левый эл неотсорт части
			strcpy(keys[j + 1], keys[j]);
			strcpy(data[j + 1], data[j]);
			j--;
		}

		strcpy(keys[j + 1], key_tmp);
		strcpy(data[j + 1], data_tmp);
	}
}

static int binary_search(char keys[][KEY_SIZE], int n, const char *target) {
	int left = 0;
	int right = n - 1;

	while (left <= right) {
		int mid = left + (right - left) / 2;
		int cmp = key_compare(keys[mid], target);

		if (cmp == 0) {
			return mid;
		}
		if (cmp < 0) {
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}

	return -1;
}

static void reverse_table(char keys[][KEY_SIZE], char data[][DATA_SIZE], int n) {
	for (int i = 0; i < n / 2; i++) {
		int j = n - 1 - i;
		char tmp_key[KEY_SIZE];
		char tmp_data[DATA_SIZE];

		strcpy(tmp_key, keys[i]);
		strcpy(keys[i], keys[j]);
		strcpy(keys[j], tmp_key);

		strcpy(tmp_data, data[i]);
		strcpy(data[i], data[j]);
		strcpy(data[j], tmp_data);
	}
}

static int read_int_line(const char *prompt) {
	char line[64];
	int value;

	while (1) {
		if (prompt != NULL) {
			printf("%s", prompt);
		}

		if (fgets(line, sizeof(line), stdin) == NULL) {
			return -1;
		}

		if (sscanf(line, "%d", &value) == 1) {
			return value;
		}

		printf("Ошибка ввода. Повторите.\n");
	}
}

int main(void) {
	char base_keys[MAX_N][KEY_SIZE];
	char base_data[MAX_N][DATA_SIZE];

	char case1_keys[MAX_N][KEY_SIZE];
	char case1_data[MAX_N][DATA_SIZE];
	char case2_keys[MAX_N][KEY_SIZE];
	char case2_data[MAX_N][DATA_SIZE];
	char case3_keys[MAX_N][KEY_SIZE];
	char case3_data[MAX_N][DATA_SIZE];

	int n;
	int i;
	int q;
    
	printf("Лабораторная работа №2: сортировка и двоичный поиск\n");
	printf("Вариант для N=21: метод 5 (простая вставка), структура 3 (строковый ключ отдельно).\n\n");
	printf("Формат ввода элементов: каждая строка вида key|data\n");

	n = read_int_line("Введите количество элементов (минимум 13, максимум 200): ");
	if (n < 13 || n > MAX_N) {
		printf("Недопустимое количество элементов.\n");
		return 1;
	}

	printf("\nВведите %d строк формата key|data:\n", n);
	for (i = 0; i < n; i++) {
		char line[KEY_SIZE + DATA_SIZE + 32];
		char *sep;

		if (fgets(line, sizeof(line), stdin) == NULL) {
			printf("Ошибка чтения строки %d.\n", i + 1);
			return 1;
		}
		cut_newline(line);

		sep = strchr(line, '|');
		if (sep == NULL) {
			printf("Неверный формат строки %d. Используйте key|data.\n", i + 1);
			return 1;
		}

		*sep = '\0';
		sep++;

		if (line[0] == '\0' || sep[0] == '\0') {
			printf("Пустой ключ или данные в строке %d.\n", i + 1);
			return 1;
		}

		strcpy(base_keys[i], line);
		base_keys[i][KEY_SIZE - 1] = '\0';
		strcpy(base_data[i], sep);
		base_data[i][DATA_SIZE - 1] = '\0';
	}

	//Случай 3: исходные данные неупорядочены
	copy_table(case3_keys, case3_data, base_keys, base_data, n);

	//Подготовка случая 1: изначально упорядоченные
	copy_table(case1_keys, case1_data, base_keys, base_data, n);
	insertion_sort(case1_keys, case1_data, n);

	//Подготовка случая 2: обратный порядок
	copy_table(case2_keys, case2_data, case1_keys, case1_data, n);
	reverse_table(case2_keys, case2_data, n);

	print_table("Случай 1: исходная таблица (уже упорядочена)", case1_keys, case1_data, n);
	insertion_sort(case1_keys, case1_data, n);
	print_table("Случай 1: после сортировки", case1_keys, case1_data, n);

	print_table("Случай 2: исходная таблица (обратный порядок)", case2_keys, case2_data, n);
	insertion_sort(case2_keys, case2_data, n);
	print_table("Случай 2: после сортировки", case2_keys, case2_data, n);

	print_table("Случай 3: исходная таблица (неупорядочена)", case3_keys, case3_data, n);
	insertion_sort(case3_keys, case3_data, n);
	print_table("Случай 3: после сортировки", case3_keys, case3_data, n);

	q = read_int_line("\nВведите число ключей для двоичного поиска: ");
	if (q < 0) {
		printf("Недопустимое число ключей.\n");
		return 1;
	}

	printf("Введите %d ключ(ей), по одному в строке:\n", q);
	for (i = 0; i < q; i++) {
		char target[KEY_SIZE];
		int pos;

		if (fgets(target, sizeof(target), stdin) == NULL) {
			printf("Ошибка чтения ключа.\n");
			return 1;
		}
		cut_newline(target);

		pos = binary_search(case3_keys, n, target);
		if (pos >= 0) {
			printf("Найдено: key=\"%s\", data=\"%s\", index=%d\n",
				   case3_keys[pos], case3_data[pos], pos);
		} else {
			printf("Ключ \"%s\" не найден.\n", target);
		}
	}

	return 0;
}
