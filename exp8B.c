#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ORDER 3   // Max keys per node

typedef struct BPlusNode {
    int keys[ORDER - 1];
    struct BPlusNode* children[ORDER];
    struct BPlusNode* next;  // For leaf nodes linked list
    int num_keys;
    bool leaf;
} BPlusNode;

typedef struct BPlusTree {
    BPlusNode* root;
} BPlusTree;

// Function prototypes
BPlusNode* createNode(bool leaf);
void insert(BPlusTree* tree, int key);
void insertNonFull(BPlusNode* node, int key);
void splitChild(BPlusNode* parent, int index);
void display(BPlusNode* node, int level);
int search(BPlusNode* node, int key);

// Create a new node
BPlusNode* createNode(bool leaf) {
    BPlusNode* node = (BPlusNode*)malloc(sizeof(BPlusNode));
    node->leaf = leaf;
    node->num_keys = 0;
    node->next = NULL;
    for(int i=0; i<ORDER; i++)
        node->children[i] = NULL;
    return node;
}

// Search key in subtree rooted at node
int search(BPlusNode* node, int key) {
    int i=0;
    while(i < node->num_keys && key > node->keys[i])
        i++;
    if (i < node->num_keys && key == node->keys[i]) {
        if(node->leaf)
            return 1; // Found in leaf
        else
            return search(node->children[i+1], key);
    }
    if(node->leaf)
        return 0; // Not found
    else
        return search(node->children[i], key);
}

// Insert key into the B+ Tree
void insert(BPlusTree* tree, int key) {
    BPlusNode* root = tree->root;
    if(root->num_keys == ORDER - 1) {
        BPlusNode* new_root = createNode(false);
        new_root->children[0] = root;
        splitChild(new_root, 0);
        tree->root = new_root;
    }
    insertNonFull(tree->root, key);
}

// Insert key into node which is not full
void insertNonFull(BPlusNode* node, int key) {
    int i = node->num_keys - 1;
    if(node->leaf) {
        // Find position and insert key
        while(i >=0 && node->keys[i] > key) {
            node->keys[i+1] = node->keys[i];
            i--;
        }
        node->keys[i+1] = key;
        node->num_keys++;
    } else {
        // Find child to recurse
        while(i >=0 && node->keys[i] > key)
            i--;
        i++;
        if(node->children[i]->num_keys == ORDER -1) {
            splitChild(node, i);
            if(key > node->keys[i])
                i++;
        }
        insertNonFull(node->children[i], key);
    }
}

// Split the child node of parent at index
void splitChild(BPlusNode* parent, int index) {
    BPlusNode* node = parent->children[index];
    BPlusNode* new_node = createNode(node->leaf);
    int mid = (ORDER - 1)/2;

    new_node->num_keys = node->num_keys - mid - 1;
    // Move keys and children
    for(int j=0; j<new_node->num_keys; j++)
        new_node->keys[j] = node->keys[mid+1+j];

    if(!node->leaf) {
        for(int j=0; j<=new_node->num_keys; j++)
            new_node->children[j] = node->children[mid+1+j];
    } else {
        new_node->next = node->next;
        node->next = new_node;
    }

    node->num_keys = mid;

    // Shift parent's children and keys
    for(int j=parent->num_keys; j>index; j--) {
        parent->children[j+1] = parent->children[j];
        parent->keys[j] = parent->keys[j-1];
    }
    parent->children[index+1] = new_node;
    parent->keys[index] = node->keys[mid];
    parent->num_keys++;
}

// Display tree keys level-wise (simple)
void display(BPlusNode* node, int level) {
    printf("Level %d: ", level);
    for(int i=0; i < node->num_keys; i++)
        printf("%d ", node->keys[i]);
    printf("\n");

    if(!node->leaf) {
        for(int i=0; i <= node->num_keys; i++)
            display(node->children[i], level + 1);
    }
}

int main() {
    BPlusTree tree;
    tree.root = createNode(true);

    int keys[] = {10, 20, 5, 6, 12, 30, 7, 17};
    int n = sizeof(keys)/sizeof(keys[0]);

    for(int i=0; i<n; i++)
        insert(&tree, keys[i]);

    printf("B+ Tree structure:\n");
    display(tree.root, 0);

    // Search keys
    int search_keys[] = {6, 15, 17};
    for(int i=0; i<3; i++) {
        int found = search(tree.root, search_keys[i]);
        if(found)
            printf("Key %d found in B+ Tree\n", search_keys[i]);
        else
            printf("Key %d not found in B+ Tree\n", search_keys[i]);
    }

    return 0;
}
