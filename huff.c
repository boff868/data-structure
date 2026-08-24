#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct HuffmanNode {
    char ch;
    int freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;

typedef struct MinHeap {
    int size;
    int capacity;
    HuffmanNode** array;
} MinHeap;

HuffmanNode* newNode(char ch, int freq) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (HuffmanNode**)malloc(capacity * sizeof(HuffmanNode*));
    return minHeap;
}

void swapHuffmanNode(HuffmanNode** a, HuffmanNode** b) {
    HuffmanNode* t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size &&
        minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < minHeap->size &&
        minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapHuffmanNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

int isSizeOne(MinHeap* minHeap) {
    return (minHeap->size == 1);
}

HuffmanNode* extractMin(MinHeap* minHeap) {
    HuffmanNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap* minHeap, HuffmanNode* huffmanNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && huffmanNode->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = huffmanNode;
}

void buildMinHeap(MinHeap* minHeap) {
    int n = minHeap->size - 1;
    int i;
    for (i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

int isLeaf(HuffmanNode* root) {
    return !(root->left) && !(root->right);
}

MinHeap* createAndBuildMinHeap(char data[], int freq[], int size) {
    MinHeap* minHeap = createMinHeap(size);
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = newNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

HuffmanNode* buildHuffmanTree(char data[], int freq[], int size) {
    HuffmanNode *left, *right, *top;
    MinHeap* minHeap = createAndBuildMinHeap(data, freq, size);

    while (!isSizeOne(minHeap)) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);
        top = newNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }
    return extractMin(minHeap);
}

void printCodes(HuffmanNode* root, int arr[], int top, char codes[256][256]) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1, codes);
    }
    if (isLeaf(root)) {
        printf("%c: ", root->ch);
        char codeStr[256] = "";
        for (int i = 0; i < top; ++i) {
            printf("%d", arr[i]);
            sprintf(codeStr + strlen(codeStr), "%d", arr[i]);
        }
        printf("\n");
        strcpy(codes[(unsigned char)root->ch], codeStr);
    }
}

void calcFreqString(const char* str, char data[], int freq[], int* size) {
    int freqTable[MAX_CHAR] = {0};
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        freqTable[(unsigned char)str[i]]++;
    }
    *size = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freqTable[i] > 0) {
            data[*size] = (char)i;
            freq[*size] = freqTable[i];
            (*size)++;
        }
    }
}

void calcFreqFile(FILE* fp, char data[], int freq[], int* size) {
    int freqTable[MAX_CHAR] = {0};
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        freqTable[(unsigned char)ch]++;
    }
    rewind(fp);
    *size = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freqTable[i] > 0) {
            data[*size] = (char)i;
            freq[*size] = freqTable[i];
            (*size)++;
        }
    }
}

void encodeString(void) {
    char inputStr[1000];
    printf("请输入字符串：");
    fgets(inputStr, sizeof(inputStr), stdin);
    inputStr[strcspn(inputStr, "\n")] = 0;

    char data[MAX_CHAR];
    int freq[MAX_CHAR];
    int size;
    calcFreqString(inputStr, data, freq, &size);

    HuffmanNode* root = buildHuffmanTree(data, freq, size);

    int arr[100], top = 0;
    char codes[256][256] = {0};
    printf("哈夫曼编码：\n");
    printCodes(root, arr, top, codes);

    printf("字符串编码结果：");
    for (int i = 0; inputStr[i] != '\0'; i++) {
        printf("%s", codes[(unsigned char)inputStr[i]]);
    }
    printf("\n");
}

void encodeFile(void) {
    char filename[256];
    printf("请输入要编码的英文文本文件名：");
    scanf("%s", filename);
    getchar();

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("无法打开文件！\n");
        return;
    }

    char data[MAX_CHAR];
    int freq[MAX_CHAR];
    int size;
    calcFreqFile(fp, data, freq, &size);

    HuffmanNode* root = buildHuffmanTree(data, freq, size);

    int arr[100], top = 0;
    char codes[256][256] = {0};
    printCodes(root, arr, top, codes);

    char outFilename[256];
    sprintf(outFilename, "%s.huff", filename);
    FILE* outFp = fopen(outFilename, "w");
    if (!outFp) {
        printf("无法创建输出文件！\n");
        fclose(fp);
        return;
    }

    fprintf(outFp, "%d\n", size);
    for (int i = 0; i < size; i++) {
        fprintf(outFp, "%c %d\n", data[i], freq[i]);
    }

    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        fprintf(outFp, "%s", codes[(unsigned char)ch]);
    }

    fclose(fp);
    fclose(outFp);
    printf("文件已编码为：%s\n", outFilename);
}

void decodeFile(void) {
    char filename[256];
    printf("请输入要解压的.huff文件名：");
    scanf("%s", filename);
    getchar();

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("无法打开文件！\n");
        return;
    }

    int size;
    fscanf(fp, "%d\n", &size);
    char data[MAX_CHAR];
    int freq[MAX_CHAR];
    for (int i = 0; i < size; i++) {
        fscanf(fp, "%c %d\n", &data[i], &freq[i]);
    }

    HuffmanNode* root = buildHuffmanTree(data, freq, size);
    HuffmanNode* curr = root;

    char outFilename[256];
    sprintf(outFilename, "%s.decoded.txt", filename);
    FILE* outFp = fopen(outFilename, "w");
    if (!outFp) {
        printf("无法创建解压文件！\n");
        fclose(fp);
        return;
    }

    char bit;
    while ((bit = fgetc(fp)) != EOF) {
        if (bit == '0') {
            curr = curr->left;
        } else if (bit == '1') {
            curr = curr->right;
        }

        if (isLeaf(curr)) {
            fputc(curr->ch, outFp);
            curr = root;
        }
    }

    fclose(fp);
    fclose(outFp);
    printf("文件已解压为：%s\n", outFilename);
}

int main(void) {
    int choice;
    while (1) {
        printf("\n===== 哈夫曼编码实验 =====\n");
        printf("1. 输入字符串，输出哈夫曼编码\n");
        printf("2. 输入英文文本文件，输出哈夫曼编码文件\n");
        printf("3. 解压缩.huff文件（附加）\n");
        printf("0. 退出\n");
        printf("请选择：");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                encodeString();
                break;
            case 2:
                encodeFile();
                break;
            case 3:
                decodeFile();
                break;
            case 0:
                printf("退出程序。\n");
                return 0;
            default:
                printf("无效选择！\n");
        }
    }
    return 0;
}
