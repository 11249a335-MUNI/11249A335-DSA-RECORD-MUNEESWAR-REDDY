#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct HashTable {
    int size;
    struct Node** table;
};

int hashFunction(int key, int size) {
    return key % size;
}

struct HashTable* createHashTable(int size) {
    struct HashTable* hashTable = (struct HashTable*)malloc(sizeof(struct HashTable));
    hashTable->size = size;
    hashTable->table = (struct Node**)malloc(size * sizeof(struct Node*));
    for(int i = 0; i < size; i++) {
        hashTable->table[i] = NULL;
    }
    return hashTable;
}

void insert(struct HashTable* hashTable, int key) {
    int index = hashFunction(key, hashTable->size);
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = hashTable->table[index];
    hashTable->table[index] = newNode;
}

int search(struct HashTable* hashTable, int key) {
    int index = hashFunction(key, hashTable->size);
    struct Node* temp = hashTable->table[index];
    while(temp) {
        if(temp->data == key) return 1;
        temp = temp->next;
    }
    return 0;
}

void delete(struct HashTable* hashTable, int key) {
    int index = hashFunction(key, hashTable->size);
    struct Node* temp = hashTable->table[index];
    struct Node* prev = NULL;
    while(temp) {
        if(temp->data == key) {
            if(prev) prev->next = temp->next;
            else hashTable->table[index] = temp->next;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void display(struct HashTable* hashTable) {
    for(int i = 0; i < hashTable->size; i++) {
        struct Node* temp = hashTable->table[i];
        if(temp) {
            printf("Index %d: ", i);
            while(temp) {
                printf("%d -> ", temp->data);
                temp = temp->next;
            }
            printf("NULL\n");
        }
    }
}

int main() {
    struct HashTable* hashTable = createHashTable(10);
    insert(hashTable, 15);
    insert(hashTable, 25);
    insert(hashTable, 35);
    insert(hashTable, 45);
    display(hashTable);
    printf("Search 25: %d\n", search(hashTable, 25));
    delete(hashTable, 25);
    display(hashTable);
    printf("Search 25: %d\n", search(hashTable, 25));
    return 0;
}
