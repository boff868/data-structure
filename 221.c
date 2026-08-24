#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100  

typedef struct {
    int data[MAXSIZE];  
    int length;         
} SeqList;

void ReverseSeqList(SeqList *L) {
    if (L == NULL || L->length <= 1) {
        return;  
    }
    
    int temp;
    int i, j;
    
    for (i = 0, j = L->length - 1; i < j; i++, j--) {
        temp = L->data[i];
        L->data[i] = L->data[j];
        L->data[j] = temp;
    }
}

void InitSeqList(SeqList *L, int arr[], int n) {
    if (n > MAXSIZE) {
        printf("数据太多，超出最大容量\n");
        return;
    }
    
    for (int i = 0; i < n; i++) {
        L->data[i] = arr[i];
    }
    L->length = n;
}

void PrintSeqList(SeqList L) {
    if (L.length == 0) {
        printf("顺序表为空\n");
        return;
    }
    
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}

int main(void) {
    int arr1[] = {1, 2, 3, 4, 5};
    SeqList L1;
    InitSeqList(&L1, arr1, 5);
    printf("原顺序表: ");
    PrintSeqList(L1);
    ReverseSeqList(&L1);
    printf("逆置后:   ");
    PrintSeqList(L1);
    return 0;
}
