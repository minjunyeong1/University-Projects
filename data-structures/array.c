#include <stdio.h>
#include <stdlib.h>

// 동적 배열 구조체
struct DA {
    int* array;     // 요소들의 배열 포인터
    int len;        // 현재 배열의 크기
    int capacity;   // 현재 배열의 용량
};

// 초기화
struct DA* initDynamicArray(int len) {
    struct DA* da = (struct DA*)malloc(sizeof(struct DA));
    da->array = (int*)malloc(len * sizeof(int));
    da->len = 0;
    da->capacity = len;
    return da;
}

// 맨 앞에 추가
void prepend(struct DA* da, int element) {
    if (da->len == da->capacity) {
        int newCapacity = da->capacity * 2;
        int* newArray = (int*)realloc(da->array, newCapacity * sizeof(int));
        if (newArray == NULL) {
            printf("메모리 할당 실패.\n");
            return;
        }
        da->array = newArray;
        da->capacity = newCapacity;
    }
    // 배열을 한 칸씩 뒤로 밀고 맨 앞에 추가
    for (int i = da->len; i > 0; i--) {
        da->array[i] = da->array[i - 1];
    }
    da->array[0] = element;
    da->len++;
}

// 맨 뒤에 추가
void append(struct DA* da, int element) {
    if (da->len == da->capacity) {
        int newCapacity = da->capacity * 2;
        int* newArray = (int*)realloc(da->array, newCapacity * sizeof(int));
        if (newArray == NULL) {
            printf("메모리 할당 실패.\n");
            return;
        }
        da->array = newArray;
        da->capacity = newCapacity;
    }
    // 배열의 끝에 추가
    da->array[da->len] = element;
    da->len++;
}

// 특정 인덱스에 추가
void insertAtIndex(struct DA* da, int element, int index) {
    if (index < 0 || index > da->len) {
        printf("잘못된 인덱스.\n");
        return;
    }
    if (da->len == da->capacity) {
        int newCapacity = da->capacity * 2;
        int* newArray = (int*)realloc(da->array, newCapacity * sizeof(int));
        if (newArray == NULL) {
            printf("메모리 할당 실패.\n");
            return;
        }
        da->array = newArray;
        da->capacity = newCapacity;
    }
    // 특정 인덱스에 요소를 추가 후 나머지 요소들을 한 칸씩 뒤로 이동시킴
    for (int i = da->len; i > index; i--) {
        da->array[i] = da->array[i - 1];
    }
    da->array[index] = element;
    da->len++;
}

// 맨 앞에서 삭제
void removeFromFront(struct DA* da) {
    if (da->len == 0) {
        printf("배열이 비어있습니다.\n");
        return;
    }
    // 맨 앞의 요소를 제거하고 나머지 요소를 한 칸씩 앞으로 이동시킴
    for (int i = 0; i < da->len - 1; i++) {
        da->array[i] = da->array[i + 1];
    }
    da->len--;
}

// 맨 뒤에서 삭제
void removeFromBack(struct DA* da) {
    if (da->len == 0) {
        printf("배열이 비어있습니다.\n");
        return;
    }
    da->array[da->len - 1] = NULL;
    da->len--;
}

// 특정 인덱스에서 삭제
void removeAtIndex(struct DA* da, int index) {
    if (index < 0 || index >= da->len) {
        printf("잘못된 인덱스.\n");
        return;
    }
    // 삭제할 요소 뒤의 요소들을 한 칸씩 앞으로 이동시킴
    for (int i = index; i < da->len - 1; i++) {
        da->array[i] = da->array[i + 1];
    }
    da->array[da->len - 1] = NULL;
    da->len--;
}

// 특정 요소에 접근하는 함수
int getElementAtIndex(struct DA* da, int index) {
    if (index < 0 || index >= da->len) {
        printf("잘못된 인덱스.\n");
        return -1; // 오류 시 -1 반환
    }
    return da->array[index];
}

// 동적 배열의 모든 요소를 출력하는 함수
void printDynamicArray(struct DA* da) {
    printf("배열: [");
    for (int i = 0; i < da->len; i++) {
        printf("%d", da->array[i]);
        if (i < da->len - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main() {
    struct DA* da = initDynamicArray(1);

    int choice, element, index;

    while (1) {
        printf("\n1. 요소 추가\n2. 요소 제거\n3. 배열 출력\n4. 특정 인덱스 요소 출력\n5. Exit\n");
        printf("명령: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("추가할 요소: ");
            scanf("%d", &element);
            printf("1. 맨 앞에 추가\n2. 맨 뒤에 추가\n3. 특정 인덱스에 추가\n");
            printf("명령: ");
            scanf("%d", &choice);
            switch (choice) {
            case 1:
                prepend(da, element);
                break;
            case 2:
                append(da, element);
                break;
            case 3:
                printf("추가할 인덱스 위치: ");
                scanf("%d", &index);
                insertAtIndex(da, element, index);
                break;
            default:
                printf("잘못된 명령.\n");
            }
            break;
        case 2:
            printf("1. 맨 앞 요소 제거\n2.맨 뒤 요소 제거\n3. 특정 인덱스 제거\n");
            printf("명령: ");
            scanf("%d", &choice);
            switch (choice) {
            case 1:
                removeFromFront(da);
                break;
            case 2:
                removeFromBack(da);
                break;
            case 3:
                printf("제거할 인덱스 위치: ");
                scanf("%d", &index);
                removeAtIndex(da, index);
                break;
            default:
                printf("잘못된 요소.\n");
            }
            break;
        case 3:
            printDynamicArray(da);
            break;
        case 4:
            printf("접근할 인덱스: ");
            scanf("%d", &index);
            int element = getElementAtIndex(da, index);
            if (element != -1) {
                printf("%d 인덱스의 요소 %d\n", index, element);
            }
            else
            {
                printf("없는 인덱스\n");
            }
            break;
        case 5:
            printf("프로그램 종료\n");
            free(da->array);
            free(da);
            exit(0);
        default:
            printf("잘못된 명령.\n");
        }
    }

    return 0;
}
