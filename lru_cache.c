#include <stdio.h>
#include <stdlib.h>

#define CAPACITY 3
#define HASH_SIZE 100

typedef struct Node {
    int key, value;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node *head, *tail;
} DoublyList;

Node* hashmap[HASH_SIZE];
DoublyList cache = {NULL, NULL};
int size = 0;

int hash(int key) {
    return key % HASH_SIZE;
}

Node* createNode(int key, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->value = value;
    node->prev = node->next = NULL;
    return node;
}

void removeNode(Node* node) {
    if (!node) return;

    if (node->prev) node->prev->next = node->next;
    else cache.head = node->next;

    if (node->next) node->next->prev = node->prev;
    else cache.tail = node->prev;
}

void addToFront(Node* node) {
    node->next = cache.head;
    node->prev = NULL;

    if (cache.head)
        cache.head->prev = node;
    cache.head = node;

    if (!cache.tail)
        cache.tail = node;
}

int get(int key) {
    Node* node = hashmap[hash(key)];
    if (!node) return -1;

    removeNode(node);
    addToFront(node);
    return node->value;
}

void put(int key, int value) {
    int idx = hash(key);
    Node* node = hashmap[idx];

    if (node) {
        node->value = value;
        removeNode(node);
        addToFront(node);
        return;
    }

    Node* newNode = createNode(key, value);

    if (size == CAPACITY) {
        hashmap[hash(cache.tail->key)] = NULL;
        Node* temp = cache.tail;
        removeNode(temp);
        free(temp);
        size--;
    }

    addToFront(newNode);
    hashmap[idx] = newNode;
    size++;
}

void display() {
    Node* curr = cache.head;
    while (curr) {
        printf("(%d,%d) ", curr->key, curr->value);
        curr = curr->next;
    }
    printf("\n");
}

int main() {
    put(1,10);
    put(2,20);
    put(3,30);
    display();

    get(1);
    display();

    put(4,40); // evicts LRU
    display();
    return 0;
}