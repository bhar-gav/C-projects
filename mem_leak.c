#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure- track allocation
typedef struct AllocationNode {
    void* address;
    size_t size;
    char file[256];
    int line;
    struct AllocationNode* next;
} AllocationNode;


static AllocationNode* registry = NULL;

// Add to registry
void add_to_registry(void* addr, size_t size, const char* file, int line) {
    AllocationNode* node = (AllocationNode*)malloc(sizeof(AllocationNode));
    node->address = addr;
    node->size = size;
    node->line = line;
    strncpy(node->file, file, 255);
    node->next = registry;
    registry = node;
}

// Remove from registry
void remove_from_registry(void* addr) {
    AllocationNode** curr = &registry;
    while (*curr) {
        if ((*curr)->address == addr) {
            AllocationNode* to_delete = *curr;
            *curr = (*curr)->next;
            free(to_delete);
            return;
        }
        curr = &((*curr)->next);
    }
}

// Wrapper Functions
void* tracked_malloc(size_t size, const char* file, int line) {
    void* ptr = malloc(size);
    if (ptr) {
        add_to_registry(ptr, size, file, line);
    }
    return ptr;
}

void tracked_free(void* ptr) {
    remove_from_registry(ptr);
    free(ptr);
}

// Report
void check_for_leaks() {
    printf("\n--- Memory Leak Report ---\n");
    if (!registry) {
        printf("No leaks detected. Clean exit!\n");
        return;
    }

    AllocationNode* curr = registry;
    while (curr) {
        printf("LEAK: %zu bytes allocated in %s:%d at address %p\n",
               curr->size, curr->file, curr->line, curr->address);
        curr = curr->next;
    }
}

// Macros : intercept calls
#define malloc(size) tracked_malloc(size, __FILE__, __LINE__)
#define free(ptr) tracked_free(ptr)



int main() {
    // freed
    int* arr = (int*)malloc(5 * sizeof(int));
    free(arr);

    // leak
    char* string = (char*)malloc(50 * sizeof(char));
    strcpy(string, "I am a memory leak");

    // leak
    double* d = (double*)malloc(sizeof(double));
    *d = 3.14;

    check_for_leaks();

    return 0;
}