// =====================================================================
// Q1. STACK USING ARRAY - Complete Implementation
// Operations: push(), pop(), peek(), isEmpty(), isFull(), size()
// =====================================================================

#include <stdio.h>
#define SIZE 5

int stack[SIZE], top = -1;

void push(int val) {
    if (top == SIZE - 1)
        printf("Stack Overflow\n");
    else
        stack[++top] = val;
}

int pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack[top--];
}

int peek() {
    if (top == -1) {
        printf("Stack Empty\n");
        return -1;
    }
    return stack[top];
}

int isEmpty() {
    return top == -1;
}

int isFull() {
    return top == SIZE - 1;
}

int size() {
    return top + 1;
}

void display() {
    if (top == -1)
        printf("Stack Empty\n");
    else {
        printf("Stack: ");
        for (int i = top; i >= 0; i--)
            printf("%d ", stack[i]);
        printf("\n");
    }
}

int main_stack() {
    printf("=== STACK OPERATIONS ===\n");
    push(10);
    push(20);
    push(30);
    display();
    printf("Peek: %d\n", peek());
    printf("Size: %d\n", size());
    printf("Popped: %d\n", pop());
    display();
    printf("Is Empty: %d\n", isEmpty());
    printf("Is Full: %d\n", isFull());
    return 0;
}


// =====================================================================
// Q2. QUEUE USING TWO STACKS
// =====================================================================

#include <stdio.h>
#define QSIZE 10

int stack1[QSIZE], stack2[QSIZE];
int top1 = -1, top2 = -1;

void push1(int x) { stack1[++top1] = x; }
int pop1() { return stack1[top1--]; }
void push2(int x) { stack2[++top2] = x; }
int pop2() { return stack2[top2--]; }

void enqueue(int x) { 
    push1(x); 
    printf("Enqueued: %d\n", x);
}

int dequeue() {
    if (top1 == -1 && top2 == -1) {
        printf("Queue Empty\n");
        return -1;
    }
    if (top2 == -1) {
        while (top1 != -1)
            push2(pop1());
    }
    return pop2();
}

int main_queue() {
    printf("\n=== QUEUE USING TWO STACKS ===\n");
    enqueue(1);
    enqueue(2);
    enqueue(3);
    printf("Dequeued: %d\n", dequeue());
    enqueue(4);
    printf("Dequeued: %d\n", dequeue());
    printf("Dequeued: %d\n", dequeue());
    return 0;
}


// =====================================================================
// Q3. INFIX TO POSTFIX CONVERSION
// =====================================================================

#include <stdio.h>
#include <ctype.h>
#define EXPSIZE 50

char exp_stack[EXPSIZE];
int exp_top = -1;

void exp_push(char c) { exp_stack[++exp_top] = c; }
char exp_pop() { return exp_stack[exp_top--]; }
char exp_peek() { return exp_stack[exp_top]; }

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

void infixToPostfix(char* infix) {
    char postfix[EXPSIZE];
    int k = 0;
    
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        
        if (isalnum(c)) {
            postfix[k++] = c;
        }
        else if (c == '(') {
            exp_push(c);
        }
        else if (c == ')') {
            while (exp_top != -1 && exp_peek() != '(')
                postfix[k++] = exp_pop();
            if (exp_top != -1) exp_pop(); // Remove '('
        }
        else {
            while (exp_top != -1 && precedence(exp_peek()) >= precedence(c))
                postfix[k++] = exp_pop();
            exp_push(c);
        }
    }
    
    while (exp_top != -1)
        postfix[k++] = exp_pop();
    
    postfix[k] = '\0';
    printf("Infix: %s\n", infix);
    printf("Postfix: %s\n", postfix);
}

int main_infix() {
    printf("\n=== INFIX TO POSTFIX ===\n");
    exp_top = -1; // Reset stack
    char infix1[] = "A+B*C-D/E";
    infixToPostfix(infix1);
    
    exp_top = -1;
    char infix2[] = "(A+B)*C-(D/E)";
    infixToPostfix(infix2);
    return 0;
}


// =====================================================================
// Q4. POSTFIX EXPRESSION EVALUATION
// =====================================================================

#include <stdio.h>
#include <ctype.h>
#define EVALSIZE 50

int eval_stack[EVALSIZE], eval_top = -1;

void eval_push(int x) { eval_stack[++eval_top] = x; }
int eval_pop() { return eval_stack[eval_top--]; }

void evaluatePostfix(char* exp) {
    eval_top = -1; // Reset stack
    
    for (int i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];
        
        if (isdigit(c)) {
            eval_push(c - '0');
        }
        else {
            int b = eval_pop();
            int a = eval_pop();
            switch (c) {
                case '+': eval_push(a + b); break;
                case '-': eval_push(a - b); break;
                case '*': eval_push(a * b); break;
                case '/': eval_push(a / b); break;
            }
        }
    }
    printf("Expression: %s\n", exp);
    printf("Result: %d\n", eval_pop());
}

int main_postfix_eval() {
    printf("\n=== POSTFIX EVALUATION ===\n");
    char exp1[] = "23*54*+9-";
    evaluatePostfix(exp1);
    
    char exp2[] = "53+82-*";
    evaluatePostfix(exp2);
    return 0;
}


// =====================================================================
// Q5. SINGLY LINKED LIST - Complete Implementation
// Operations: insertBegin, insertEnd, insertAtPos, deleteBegin, 
//            deleteEnd, deleteValue, deleteAfter, display
// =====================================================================

#include <stdio.h>
#include <stdlib.h>

struct SNode {
    int data;
    struct SNode* next;
};
struct SNode* sll_head = NULL;

void sll_insertBegin(int val) {
    struct SNode* newNode = malloc(sizeof(struct SNode));
    newNode->data = val;
    newNode->next = sll_head;
    sll_head = newNode;
    printf("Inserted %d at beginning\n", val);
}

void sll_insertEnd(int val) {
    struct SNode* newNode = malloc(sizeof(struct SNode));
    newNode->data = val;
    newNode->next = NULL;
    
    if (!sll_head) {
        sll_head = newNode;
    } else {
        struct SNode* temp = sll_head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }
    printf("Inserted %d at end\n", val);
}

void sll_insertAtPos(int val, int pos) {
    if (pos == 1) {
        sll_insertBegin(val);
        return;
    }
    
    struct SNode* newNode = malloc(sizeof(struct SNode));
    newNode->data = val;
    
    struct SNode* temp = sll_head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    
    if (temp == NULL) {
        printf("Position out of bounds\n");
        free(newNode);
        return;
    }
    
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted %d at position %d\n", val, pos);
}

void sll_deleteBegin() {
    if (!sll_head) {
        printf("List is empty\n");
        return;
    }
    struct SNode* temp = sll_head;
    sll_head = sll_head->next;
    printf("Deleted %d from beginning\n", temp->data);
    free(temp);
}

void sll_deleteEnd() {
    if (!sll_head) {
        printf("List is empty\n");
        return;
    }
    
    if (sll_head->next == NULL) {
        printf("Deleted %d from end\n", sll_head->data);
        free(sll_head);
        sll_head = NULL;
        return;
    }
    
    struct SNode* temp = sll_head;
    while (temp->next->next) temp = temp->next;
    printf("Deleted %d from end\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

void sll_deleteValue(int val) {
    if (!sll_head) {
        printf("List is empty\n");
        return;
    }
    
    struct SNode* temp = sll_head, *prev = NULL;
    
    if (temp && temp->data == val) {
        sll_head = temp->next;
        printf("Deleted %d\n", val);
        free(temp);
        return;
    }
    
    while (temp && temp->data != val) {
        prev = temp;
        temp = temp->next;
    }
    
    if (!temp) {
        printf("Value %d not found\n", val);
        return;
    }
    
    prev->next = temp->next;
    printf("Deleted %d\n", val);
    free(temp);
}

void sll_deleteAfter(int val) {
    struct SNode* temp = sll_head;
    
    while (temp && temp->data != val)
        temp = temp->next;
    
    if (!temp || !temp->next) {
        printf("Cannot delete: node not found or no node after %d\n", val);
        return;
    }
    
    struct SNode* toDelete = temp->next;
    temp->next = toDelete->next;
    printf("Deleted %d (node after %d)\n", toDelete->data, val);
    free(toDelete);
}

void sll_display() {
    if (!sll_head) {
        printf("List is empty\n");
        return;
    }
    struct SNode* temp = sll_head;
    printf("List: ");
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main_singly_ll() {
    printf("\n=== SINGLY LINKED LIST ===\n");
    sll_head = NULL; // Reset
    
    sll_insertEnd(10);
    sll_insertEnd(20);
    sll_insertEnd(30);
    sll_insertBegin(5);
    sll_display();
    
    sll_insertAtPos(15, 3);
    sll_display();
    
    sll_deleteBegin();
    sll_display();
    
    sll_deleteEnd();
    sll_display();
    
    sll_deleteValue(15);
    sll_display();
    
    sll_insertEnd(40);
    sll_display();
    
    sll_deleteAfter(20);
    sll_display();
    
    return 0;
}


// =====================================================================
// Q6. CIRCULAR LINKED LIST - Complete Implementation
// Operations: insertBegin, insertEnd, insertAtPos, deleteBegin,
//            deleteEnd, deleteValue, display
// =====================================================================

#include <stdio.h>
#include <stdlib.h>

struct CNode {
    int data;
    struct CNode* next;
};
struct CNode* cll_tail = NULL;

void cll_insertBegin(int val) {
    struct CNode* newNode = malloc(sizeof(struct CNode));
    newNode->data = val;
    
    if (!cll_tail) {
        cll_tail = newNode;
        newNode->next = newNode;
    } else {
        newNode->next = cll_tail->next;
        cll_tail->next = newNode;
    }
    printf("Inserted %d at beginning\n", val);
}

void cll_insertEnd(int val) {
    struct CNode* newNode = malloc(sizeof(struct CNode));
    newNode->data = val;
    
    if (!cll_tail) {
        cll_tail = newNode;
        newNode->next = newNode;
    } else {
        newNode->next = cll_tail->next;
        cll_tail->next = newNode;
        cll_tail = newNode;
    }
    printf("Inserted %d at end\n", val);
}

void cll_insertAtPos(int val, int pos) {
    if (pos == 1) {
        cll_insertBegin(val);
        return;
    }
    
    if (!cll_tail) {
        printf("List is empty\n");
        return;
    }
    
    struct CNode* newNode = malloc(sizeof(struct CNode));
    newNode->data = val;
    
    struct CNode* temp = cll_tail->next;
    for (int i = 1; i < pos - 1 && temp != cll_tail; i++)
        temp = temp->next;
    
    newNode->next = temp->next;
    temp->next = newNode;
    
    if (temp == cll_tail)
        cll_tail = newNode;
    
    printf("Inserted %d at position %d\n", val, pos);
}

void cll_deleteBegin() {
    if (!cll_tail) {
        printf("List is empty\n");
        return;
    }
    
    struct CNode* head = cll_tail->next;
    
    if (head == cll_tail) {
        printf("Deleted %d from beginning\n", head->data);
        free(head);
        cll_tail = NULL;
    } else {
        cll_tail->next = head->next;
        printf("Deleted %d from beginning\n", head->data);
        free(head);
    }
}

void cll_deleteEnd() {
    if (!cll_tail) {
        printf("List is empty\n");
        return;
    }
    
    struct CNode* head = cll_tail->next;
    
    if (head == cll_tail) {
        printf("Deleted %d from end\n", cll_tail->data);
        free(cll_tail);
        cll_tail = NULL;
        return;
    }
    
    struct CNode* temp = head;
    while (temp->next != cll_tail)
        temp = temp->next;
    
    printf("Deleted %d from end\n", cll_tail->data);
    temp->next = cll_tail->next;
    free(cll_tail);
    cll_tail = temp;
}

void cll_deleteValue(int val) {
    if (!cll_tail) {
        printf("List is empty\n");
        return;
    }
    
    struct CNode *curr = cll_tail->next, *prev = cll_tail;
    
    do {
        if (curr->data == val) {
            if (curr == cll_tail && curr->next == cll_tail) {
                cll_tail = NULL;
            } else {
                prev->next = curr->next;
                if (curr == cll_tail)
                    cll_tail = prev;
            }
            printf("Deleted %d\n", val);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != cll_tail->next);
    
    printf("Value %d not found\n", val);
}

void cll_display() {
    if (!cll_tail) {
        printf("List is empty\n");
        return;
    }
    struct CNode* temp = cll_tail->next;
    printf("List: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != cll_tail->next);
    printf("\n");
}

int main_circular_ll() {
    printf("\n=== CIRCULAR LINKED LIST ===\n");
    cll_tail = NULL; // Reset
    
    cll_insertEnd(10);
    cll_insertEnd(20);
    cll_insertEnd(30);
    cll_display();
    
    cll_insertBegin(5);
    cll_display();
    
    cll_insertAtPos(15, 3);
    cll_display();
    
    cll_deleteBegin();
    cll_display();
    
    cll_deleteEnd();
    cll_display();
    
    cll_deleteValue(15);
    cll_display();
    
    return 0;
}


// =====================================================================
// Q7. DOUBLY LINKED LIST - Complete Implementation
// Operations: insertBegin, insertEnd, insertAtPos, deleteBegin,
//            deleteEnd, deleteValue, deleteBefore, deleteAfter, display
// =====================================================================

#include <stdio.h>
#include <stdlib.h>

struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
};
struct DNode* dll_head = NULL;

void dll_insertBegin(int val) {
    struct DNode* newNode = malloc(sizeof(struct DNode));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = dll_head;
    
    if (dll_head)
        dll_head->prev = newNode;
    dll_head = newNode;
    printf("Inserted %d at beginning\n", val);
}

void dll_insertEnd(int val) {
    struct DNode* newNode = malloc(sizeof(struct DNode));
    newNode->data = val;
    newNode->next = NULL;
    
    if (!dll_head) {
        newNode->prev = NULL;
        dll_head = newNode;
    } else {
        struct DNode* temp = dll_head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }
    printf("Inserted %d at end\n", val);
}

void dll_insertAtPos(int val, int pos) {
    if (pos == 1) {
        dll_insertBegin(val);
        return;
    }
    
    struct DNode* newNode = malloc(sizeof(struct DNode));
    newNode->data = val;
    
    struct DNode* temp = dll_head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    
    if (!temp) {
        printf("Position out of bounds\n");
        free(newNode);
        return;
    }
    
    newNode->next = temp->next;
    newNode->prev = temp;
    
    if (temp->next)
        temp->next->prev = newNode;
    temp->next = newNode;
    printf("Inserted %d at position %d\n", val, pos);
}

void dll_deleteBegin() {
    if (!dll_head) {
        printf("List is empty\n");
        return;
    }
    
    struct DNode* temp = dll_head;
    dll_head = dll_head->next;
    
    if (dll_head)
        dll_head->prev = NULL;
    
    printf("Deleted %d from beginning\n", temp->data);
    free(temp);
}

void dll_deleteEnd() {
    if (!dll_head) {
        printf("List is empty\n");
        return;
    }
    
    struct DNode* temp = dll_head;
    
    if (!temp->next) {
        printf("Deleted %d from end\n", temp->data);
        free(temp);
        dll_head = NULL;
        return;
    }
    
    while (temp->next) temp = temp->next;
    
    printf("Deleted %d from end\n", temp->data);
    temp->prev->next = NULL;
    free(temp);
}

void dll_deleteValue(int val) {
    if (!dll_head) {
        printf("List is empty\n");
        return;
    }
    
    struct DNode* temp = dll_head;
    
    while (temp && temp->data != val)
        temp = temp->next;
    
    if (!temp) {
        printf("Value %d not found\n", val);
        return;
    }
    
    if (temp->prev)
        temp->prev->next = temp->next;
    else
        dll_head = temp->next;
    
    if (temp->next)
        temp->next->prev = temp->prev;
    
    printf("Deleted %d\n", val);
    free(temp);
}

void dll_deleteBefore(int val) {
    if (!dll_head || !dll_head->next) {
        printf("Cannot delete: insufficient nodes\n");
        return;
    }
    
    struct DNode* temp = dll_head;
    
    while (temp && temp->data != val)
        temp = temp->next;
    
    if (!temp || !temp->prev) {
        printf("Cannot delete: node not found or no node before %d\n", val);
        return;
    }
    
    struct DNode* toDelete = temp->prev;
    
    if (toDelete->prev)
        toDelete->prev->next = temp;
    else
        dll_head = temp;
    
    temp->prev = toDelete->prev;
    printf("Deleted %d (node before %d)\n", toDelete->data, val);
    free(toDelete);
}

void dll_deleteAfter(int val) {
    struct DNode* temp = dll_head;
    
    while (temp && temp->data != val)
        temp = temp->next;
    
    if (!temp || !temp->next) {
        printf("Cannot delete: node not found or no node after %d\n", val);
        return;
    }
    
    struct DNode* toDelete = temp->next;
    temp->next = toDelete->next;
    
    if (toDelete->next)
        toDelete->next->prev = temp;
    
    printf("Deleted %d (node after %d)\n", toDelete->data, val);
    free(toDelete);
}

void dll_display() {
    if (!dll_head) {
        printf("List is empty\n");
        return;
    }
    struct DNode* temp = dll_head;
    printf("List: ");
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main_doubly_ll() {
    printf("\n=== DOUBLY LINKED LIST ===\n");
    dll_head = NULL; // Reset
    
    dll_insertEnd(10);
    dll_insertEnd(20);
    dll_insertEnd(30);
    dll_insertEnd(40);
    dll_display();
    
    dll_insertBegin(5);
    dll_display();
    
    dll_insertAtPos(25, 4);
    dll_display();
    
    dll_deleteBegin();
    dll_display();
    
    dll_deleteEnd();
    dll_display();
    
    dll_deleteValue(25);
    dll_display();
    
    dll_insertEnd(50);
    dll_insertEnd(60);
    dll_display();
    
    dll_deleteAfter(20);
    dll_display();
    
    dll_deleteBefore(50);
    dll_display();
    
    return 0;
}


// =====================================================================
// Q8. TREE TRAVERSALS - Inorder, Preorder, Postorder
// =====================================================================

#include <stdio.h>
#include <stdlib.h>

struct TNode {
    int data;
    struct TNode* left;
    struct TNode* right;
};

struct TNode* newTNode(int val) {
    struct TNode* node = malloc(sizeof(struct TNode));
    node->data = val;
    node->left = node->right = NULL;
    return node;
}

void inorder(struct TNode* root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct TNode* root) {
    if (root) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct TNode* root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main_tree_traversals() {
    printf("\n=== TREE TRAVERSALS ===\n");
    struct TNode* root = newTNode(1);
    root->left = newTNode(2);
    root->right = newTNode(3);
    root->left->left = newTNode(4);
    root->left->right = newTNode(5);
    root->right->left = newTNode(6);
    root->right->right = newTNode(7);

    printf("Inorder: ");
    inorder(root);
    printf("\nPreorder: ");
    preorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\n");
    return 0;
}


// =====================================================================
// Q9. BINARY SEARCH TREE - Insert, Delete, Search
// =====================================================================

#include <stdio.h>
#include <stdlib.h>

struct BSTNode {
    int data;
    struct BSTNode *left, *right;
};

struct BSTNode* newBSTNode(int val) {
    struct BSTNode* node = malloc(sizeof(struct BSTNode));
    node->data = val;
    node->left = node->right = NULL;
    return node;
}

struct BSTNode* bst_insert(struct BSTNode* root, int val) {
    if (!root) return newBSTNode(val);
    
    if (val < root->data)
        root->left = bst_insert(root->left, val);
    else if (val > root->data)
        root->right = bst_insert(root->right, val);
    
    return root;
}

struct BSTNode* minValueNode(struct BSTNode* node) {
    struct BSTNode* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

struct BSTNode* bst_delete(struct BSTNode* root, int val) {
    if (!root) return root;
    
    if (val < root->data)
        root->left = bst_delete(root->left, val);
    else if (val > root->data)
        root->right = bst_delete(root->right, val);
    else {
        // Node with only one child or no child
        if (!root->left) {
            struct BSTNode* temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            struct BSTNode* temp = root->left;
            free(root);
            return temp;
        }
        
        // Node with two children
        struct BSTNode* temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = bst_delete(root->right, temp->data);
    }
    return root;
}

struct BSTNode* bst_search(struct BSTNode* root, int val) {
    if (!root || root->data == val)
        return root;
    
    if (val < root->data)
        return bst_search(root->left, val);
    
    return bst_search(root->right, val);
}

void bst_inorder(struct BSTNode* root) {
    if (root) {
        bst_inorder(root->left);
        printf("%d ", root->data);
        bst_inorder(root->right);
    }
}

int main_bst() {
    printf("\n=== BINARY SEARCH TREE ===\n");
    struct BSTNode* root = NULL;
    
    root = bst_insert(root, 50);
    root = bst_insert(root, 30);
    root = bst_insert(root, 70);
    root = bst_insert(root, 20);
    root = bst_insert(root, 40);
    root = bst_insert(root, 60);
    root = bst_insert(root, 80);

    printf("Inorder traversal: ");
    bst_inorder(root);
    printf("\n");
    
    printf("Searching for 40: %s\n", bst_search(root, 40) ? "Found" : "Not Found");
    printf("Searching for 90: %s\n", bst_search(root, 90) ? "Found" : "Not Found");
    
    printf("Deleting 50\n");
    root = bst_delete(root, 50);
    printf("Inorder traversal: ");
    bst_inorder(root);
    printf("\n");
    
    printf("Deleting 30\n");
    root = bst_delete(root, 30);
    printf("Inorder traversal: ");
    bst_inorder(root);
    printf("\n");
    
    return 0;
}


// =====================================================================
// Q10. SORTING ALGORITHMS
// Bubble Sort, Selection Sort, Insertion Sort, Quick Sort, Merge Sort
// =====================================================================

#include <stdio.h>

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (a[j] > a[j+1])
                swap(&a[j], &a[j+1]);
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j+1] = a[j];
            j--;
        }
        a[j+1] = key;
    }
}

void selectionSort(int a[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min = i;
        for (int j = i+1; j < n; j++)
            if (a[j] < a[min])
                min = j;
        swap(&a[i], &a[min]);
    }
}

int partition(int a[], int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(&a[i], &a[j]);
        }
    }
    swap(&a[i+1], &a[high]);
    return i + 1;
}

void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pi = partition(a, low, high);
        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[n1], R[n2];
    
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            a[k++] = L[i++];
        else
            a[k++] = R[j++];
    }
    
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}

void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        merge(a, l, m, r);
    }
}

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int main_sorting() {
    printf("\n=== SORTING ALGORITHMS ===\n");
    int n = 5;

    int a1[] = {64, 25, 12, 22, 11};
    printf("Original: ");
    printArray(a1, n);
    bubbleSort(a1, n);
    printf("Bubble Sort: ");
    printArray(a1, n);

    int a2[] = {64, 25, 12, 22, 11};
    insertionSort(a2, n);
    printf("Insertion Sort: ");
    printArray(a2, n);

    int a3[] = {64, 25, 12, 22, 11};
    selectionSort(a3, n);
    printf("Selection Sort: ");
    printArray(a3, n);

    int a4[] = {64, 25, 12, 22, 11};
    quickSort(a4, 0, n - 1);
    printf("Quick Sort: ");
    printArray(a4, n);

    int a5[] = {64, 25, 12, 22, 11};
    mergeSort(a5, 0, n - 1);
    printf("Merge Sort: ");
    printArray(a5, n);
    
    return 0;
}


// =====================================================================
// MAIN FUNCTION - Run all programs
// =====================================================================

int main() {
    printf("========================================\n");
    printf("   DATA STRUCTURES - ALL PROGRAMS\n");
    printf("========================================\n");
    
    main_stack();
    main_queue();
    main_infix();
    main_postfix_eval();
    main_singly_ll();
    main_circular_ll();
    main_doubly_ll();
    main_tree_traversals();
    main_bst();
    main_sorting();
    
    printf("\n========================================\n");
    printf("   ALL PROGRAMS COMPLETED\n");
    printf("========================================\n");
    
    return 0;
}
