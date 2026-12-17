#include <stdio.h>
#include <stdlib.h>

// 리스트 노드 구조체
struct Node {
    int data;
    struct Node* next;
};

// 리스트 구조체
struct LinkedList {
    struct Node* head;
    struct Node* tail;
};

// 새 노드 생성
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 초기화
struct LinkedList* createLinkedList() {
    struct LinkedList* list = (struct LinkedList*)malloc(sizeof(struct LinkedList));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

// 맨 뒤에 삽입
void insertAtEnd(struct LinkedList* list, int data) {
    struct Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
    }
    else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

// 맨 앞에 삽입
void insertAtFront(struct LinkedList* list, int data) {
    struct Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
    }
    else {
        newNode->next = list->head;
        list->head = newNode;
    }
}

// 특정 인덱스에 요소 삽입
void insertAtIndex(struct LinkedList* list, int data, int index) {
    if (index < 0) {
        printf("잘못된 인덱스.\n");
        return;
    }
    if (index == 0) {
        insertAtFront(list, data);
        return;
    }
    struct Node* newNode = createNode(data);
    struct Node* temp = list->head;
    for (int i = 0; i < index - 1; i++) {
        if (temp == NULL) {
            printf("잘못된 인덱스.\n");
            return;
        }
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("잘못된 인덱스.\n");
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    if (newNode->next == NULL) {
        list->tail = newNode;
    }
}

// 맨 앞 요소 삭제
void deleteAtFront(struct LinkedList* list) {
    if (list->head == NULL) {
        printf("리스트가 비어있습니다.\n");
        return;
    }
    struct Node* toDelete = list->head;
    list->head = list->head->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    free(toDelete);
}

// 맨 뒤 요소 삭제
void deleteAtEnd(struct LinkedList* list) {
    if (list->head == NULL) {
        printf("리스트가 비어있습니다.\n");
        return;
    }
    if (list->head->next == NULL) {
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
        return;
    }
    struct Node* temp = list->head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    struct Node* toDelete = temp->next;
    temp->next = NULL;
    list->tail = temp;
    free(toDelete);
}

// 특정 인덱스 요소 삭제
void deleteAtIndex(struct LinkedList* list, int index) {
    if (index < 0) {
        printf("잘못된 인덱스.\n");
        return;
    }
    if (index == 0) {
        deleteAtFront(list);
        return;
    }
    struct Node* temp = list->head;
    for (int i = 0; i < index - 1; i++) {
        if (temp == NULL || temp->next == NULL) {
            printf("잘못된 인덱스.\n");
            return;
        }
        temp = temp->next;
    }
    if (temp->next == NULL) {
        printf("잘못된 인덱스.\n");
        return;
    }
    struct Node* toDelete = temp->next;
    temp->next = temp->next->next;
    if (temp->next == NULL) {
        list->tail = temp;
    }
    free(toDelete);
}

// 출력
void display(struct LinkedList* list) {
    struct Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// 특정 인덱스의 요소 출력
void displayAtIndex(struct LinkedList* list, int index) {
    struct Node* temp = list->head;
    int count = 0;
    while (temp != NULL) {
        if (count == index) {
            printf("%d 인덱스의 요소: %d\n", index, temp->data);
            return;
        }
        temp = temp->next;
        count++;
    }
    printf("없는 인덱스.\n");
}

int main() {
    struct LinkedList* list = createLinkedList();

    int choice, data, index;

    while (1) {
        printf("1. 맨앞에 삽입\n");
        printf("2. 끝에 삽입\n");
        printf("3. 선택한 인덱스에 삽입\n");
        printf("4. 맨앞 요소 삭제\n");
        printf("5. 맨뒤 요소 삭제\n");
        printf("6. 특정요소 인덱스 삭제\n");
        printf("7. 리스트 출력\n");
        printf("8. 특정 인덱스의 요소 출력\n");
        printf("9. 프로그래밍 끝내기\n");
        printf("명령>> ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("데이터 입력: ");
            scanf("%d", &data);
            insertAtFront(list, data);
            break;
        case 2:
            printf("데이터 입력: ");
            scanf("%d", &data);
            insertAtEnd(list, data);
            break;
        case 3:
            printf("데이터 입력: ");
            scanf("%d", &data);
            printf("인덱스: ");
            scanf("%d", &index);
            insertAtIndex(list, data, index);
            break;
        case 4:
            deleteAtFront(list);
            break;
        case 5:
            deleteAtEnd(list);
            break;
        case 6:
            printf("인덱스: ");
            scanf("%d", &index);
            deleteAtIndex(list, index);
            break;
        case 7:
            printf("list: ");
            display(list);
            break;
        case 8:
            printf("인덱스: ");
            scanf("%d", &index);
            displayAtIndex(list, index);
            break;
        case 9:
            printf("종료\n");
            exit(0);
        default:
            printf("없는 명령\n");
        }
    }

    return 0;
}