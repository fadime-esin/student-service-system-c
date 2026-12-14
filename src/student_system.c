#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QUEUE_SIZE 10
#define STACK_SIZE 10


struct student {
    char first_name[12];
    char last_name[12];
    int std_id;
    char department[3];
    float GPA;
};





struct listNode {
    struct student info;
    struct listNode *next;
};

struct listNode *head = NULL;

void insertEnd(struct student s) {
    struct listNode *newNode = (struct listNode*)malloc(sizeof(struct listNode));
    newNode->info = s;
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
    } else {
        struct listNode *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}


void displayList() {
    struct listNode *temp = head;
    if (head == NULL) { printf("\nList is empty.\n"); return; }
    printf("\n===== STUDENT LIST =====\n");
    while (temp != NULL) {
        printf("%s %s | ID: %d | Dept: %s | GPA: %.2f\n",
            temp->info.first_name, temp->info.last_name,
            temp->info.std_id, temp->info.department, temp->info.GPA);
        temp = temp->next;
    }
}

void searchStudent(int id) {
    struct listNode *temp = head;
    while (temp != NULL) {
        if (temp->info.std_id == id) {
            printf("\nStudent Found:\n");
            printf("%s %s | GPA: %.2f\n",
                temp->info.first_name, temp->info.last_name, temp->info.GPA);
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent not found.\n");
}

void deleteStudent(int id) {
    struct listNode *temp = head, *prev = NULL;
    while (temp != NULL) {
        if (temp->info.std_id == id) {
            if (prev == NULL) head = temp->next;
            else prev->next = temp->next;
            free(temp);
            printf("\nStudent deleted.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("\nStudent not found.\n");
}


struct queue {
    struct student std_info[QUEUE_SIZE];
    int front, rear, count;
};
struct queue q;

void initQueue()      { q.front = 0; q.rear = -1; q.count = 0; }
int  isQueueEmpty()   { return q.count == 0; }
int  isQueueFull()    { return q.count == QUEUE_SIZE; }

void enqueue(struct student s) {
    if (isQueueFull()) { printf("\nQueue is full.\n"); return; }
    q.rear = (q.rear + 1) % QUEUE_SIZE;
    q.std_info[q.rear] = s;
    q.count++;
}

void createQueueFromList() {
    struct listNode *temp = head;
    while (temp != NULL) { enqueue(temp->info); temp = temp->next; }
    printf("\nQueue created from linked list.\n");
}

void displayQueue() {
    int i, index;
    if (isQueueEmpty()) { printf("\nQueue is empty.\n"); return; }
    printf("\n===== QUEUE =====\n");
    index = q.front;
    for (i = 0; i < q.count; i++) {
        printf("%s %s | ID: %d\n",
            q.std_info[index].first_name,
            q.std_info[index].last_name,
            q.std_info[index].std_id);
        index = (index + 1) % QUEUE_SIZE;
    }
}


struct stack {
    struct student std_info[STACK_SIZE];
    int top;
};
struct stack st;

void initStack(){
     st.top = -1; 
    }
int  isStackEmpty(){ 
    return st.top == -1; 
}
int  isStackFull() { 
    return st.top == STACK_SIZE - 1;
 }

void push(struct student s) {
    if (isStackFull()){
         printf("\nStack is full.\n"); 
         return; 
        }
    st.std_info[++st.top] = s;
}

void pop() {
    if (isStackEmpty()) { printf("\nStack is empty.\n"); return; }
    printf("\nRemoved from stack: %s %s\n",
        st.std_info[st.top].first_name, st.std_info[st.top].last_name);
    st.top--;
}

void displayStack() {
    int i;
    if (isStackEmpty()) { printf("\nStack is empty.\n"); return; }
    printf("\n===== STACK (Served Students) =====\n");
    for (i = st.top; i >= 0; i--)
        printf("%s %s | ID: %d\n",
            st.std_info[i].first_name,
            st.std_info[i].last_name,
            st.std_info[i].std_id);
}


void serveStudent() {
    struct student served;
    if (isQueueEmpty()) { printf("\nQueue is empty.\n"); return; }
    served = q.std_info[q.front];
    q.front = (q.front + 1) % QUEUE_SIZE;
    q.count--;
    printf("\nServing: %s %s\n", served.first_name, served.last_name);
    push(served);
}

// ================= BST =================
struct treeNode {
    struct student info;
    struct treeNode *left, *right;
};
struct treeNode *root = NULL;

struct treeNode* insertBST(struct treeNode *node, struct student s) {
    if (node == NULL) {
        struct treeNode *n = (struct treeNode*)malloc(sizeof(struct treeNode));
        n->info = s; n->left = n->right = NULL;
        return n;
    }
    if (s.std_id < node->info.std_id)      node->left  = insertBST(node->left,  s);
    else if (s.std_id > node->info.std_id) node->right = insertBST(node->right, s);
    return node;
}

void buildTree() {
    struct listNode *temp = head;
    while (temp != NULL) { root = insertBST(root, temp->info); temp = temp->next; }
    printf("\nBinary Search Tree created.\n");
}

void inorder(struct treeNode *node) {
    if (node != NULL) {
        inorder(node->left);
        printf("%s %s | ID: %d | GPA: %.2f\n",
            node->info.first_name, node->info.last_name,
            node->info.std_id, node->info.GPA);
        inorder(node->right);
    }
}

void searchBST(struct treeNode *node, int id) {
    if (node == NULL) { printf("\nStudent not found.\n"); return; }
    if (id == node->info.std_id) {
        printf("\nStudent Found in BST:\n%s %s | GPA: %.2f\n",
            node->info.first_name, node->info.last_name, node->info.GPA);
        return;
    }
    if (id < node->info.std_id) searchBST(node->left,  id);
    else                         searchBST(node->right, id);
}


void freeList() {
    struct listNode *temp;
    while (head != NULL) { temp = head; head = head->next; free(temp); }
}

void freeTree(struct treeNode *node) {
    if (node != NULL) { freeTree(node->left); freeTree(node->right); free(node); }
}


int main() {
    int choice, id;

    initQueue();
    initStack();


    printf("Loading students manually into the linked list...\n");

    struct student s1 = {"Ali",   "Yilmaz", 23021401, "CE", 3.45};
    struct student s2 = {"Sara",  "Kaya",   23021402, "E",  3.10};
    struct student s3 = {"Omar",  "Demir",  23021403, "CE", 2.85};
    struct student s4 = {"Lina",  "Can",    23021404, "E",  3.75};
    struct student s5 = {"Mert",  "Arslan", 23021405, "CE", 2.95};
    struct student s6 = {"Ayse",  "Omer",   23021406, "E",  3.60};
    struct student s7 = {"Kemal", "Sahin",  23021407, "CE", 3.20};
    struct student s8 = {"Dina",  "Kurt",   23021408, "E",  3.80};

    insertEnd(s1);
    insertEnd(s2);
    insertEnd(s3);
    insertEnd(s4);
    insertEnd(s5);
    insertEnd(s6);
    insertEnd(s7);
    insertEnd(s8);

    printf("8 students added to the linked list.\n");

    while (1) {
        printf("\n========== CENG214 Student Service System ==========\n");
        printf("1.  Display linked list\n");
        printf("2.  Delete student by ID\n");
        printf("3.  Search student in linked list\n");
        printf("4.  Create service queue from linked list\n");
        printf("5.  Display queue\n");
        printf("6.  Serve next student (dequeue -> push stack)\n");
        printf("7.  Display stack\n");
        printf("8.  Pop from stack\n");
        printf("9.  Build BST\n");
        printf("10. Display BST inorder\n");
        printf("11. Search BST by ID\n");
        printf("12. Exit\n");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:  displayList();  break;
            case 2:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;
            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                searchStudent(id);
                break;
                
            case 4:  createQueueFromList(); 
            break;

            case 5:  displayQueue();        
            break;

            case 6:  serveStudent();       
            break;
            
            case 7:  displayStack();       
             break;

            case 8:  pop();                 
            break;

            case 9:  buildTree();          
            break;

            case 10:
                printf("\n===== BST INORDER =====\n");
                inorder(root);
                break;
            case 11:
                printf("Enter ID to search in BST: ");
                scanf("%d", &id);
                searchBST(root, id);
                break;
            case 12:
                freeList();
                freeTree(root);
                printf("\nMemory cleared. Program ended.\n");
                exit(0);
            default:
                printf("\nInvalid choice.\n");
        }
    }
    return 0;
}
