#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATTERN_LEN 9  

char *read_pi_digits(const char *filename, long *len) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("无法打开文件：%s\n", filename);
        return NULL;
    }

    long capacity = 1024;
    long size = 0;
    char *digits = (char *)malloc(capacity * sizeof(char));
    if (digits == NULL) {
        printf("内存分配失败！\n");
        fclose(fp);
        return NULL;
    }

    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (isdigit(ch)) {
            if (size + 1 >= capacity) {
                capacity *= 2;
                char *temp = (char *)realloc(digits, capacity * sizeof(char));
                if (temp == NULL) {
                    printf("内存扩容失败！\n");
                    free(digits);
                    fclose(fp);
                    return NULL;
                }
                digits = temp;
            }
            digits[size++] = (char)ch;
        }
    }

    digits[size] = '\0';
    *len = size;

    fclose(fp);
    return digits;
}

int bf_match(const char *text, const char *pattern) {
    int i = 0, j = 0;
    int text_len = strlen(text);
    int pattern_len = strlen(pattern);

    while (i < text_len && j < pattern_len) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        } else {
            i = i - j + 1;  
            j = 0;          
        }
    }

    if (j == pattern_len) {
        return i - j;
    } else {
        return -1;
    }
}

int is_valid_birthday(const char *s) {
    if (strlen(s) != 8) return 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isdigit(s[i])) return 0;
    }
    return 1;
}

int main(void) {
    char birthday[MAX_PATTERN_LEN];
    long pi_len;
    char *pi_digits;

    printf("请输入你的8位生日（例如20061001）：");
    scanf("%8s", birthday);

    if (!is_valid_birthday(birthday)) {
        printf("输入格式错误！请输入8位数字生日。\n");
        return 1;
    }

    pi_digits = read_pi_digits("Pi - Dec - Chudnovsky.txt", &pi_len);
    if (pi_digits == NULL) {
        return 1;
    }

    if (pi_len < 2) {
        printf("π 文件内容异常！\n");
        free(pi_digits);
        return 1;
    }

    int pos = bf_match(pi_digits + 1, birthday);

    if (pos != -1) {
        printf("匹配成功！你的生日首次出现在 π 的小数点后第 %d 位。\n", pos + 1);
    } else {
        printf("未在当前长度的 π 中找到。\n");
    }

    free(pi_digits);
    return 0;
}
