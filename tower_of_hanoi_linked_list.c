#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int disk;
    struct Node *next;
};

struct Stack
{
    struct Node *top;
};

/* Create an empty stack */
struct Stack *createStack()
{
    struct Stack *stack = (struct Stack *)malloc(sizeof(struct Stack));

    if (stack == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    stack->top = NULL;

    return stack;
}

/* Push a disk into the stack */
void push(struct Stack *stack, int disk)
{
    struct Node *newNode;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newNode->disk = disk;
    newNode->next = stack->top;
    stack->top = newNode;
}

/* Pop a disk from the stack */
int pop(struct Stack *stack)
{
    struct Node *temp;
    int disk;

    if (stack->top == NULL)
    {
        return -1;
    }

    temp = stack->top;
    disk = temp->disk;

    stack->top = stack->top->next;

    free(temp);

    return disk;
}

/* Return the top disk */
int peek(struct Stack *stack)
{
    if (stack->top == NULL)
    {
        return -1;
    }

    return stack->top->disk;
}

/* Display the stack */
void displayStack(struct Stack *stack)
{
    struct Node *temp = stack->top;

    while (temp != NULL)
    {
        printf("%d ", temp->disk);
        temp = temp->next;
    }

    printf("\n");
}

/* Move one disk from one stack to another */
void moveDisk(struct Stack *source, struct Stack *destination,
              char sourceName, char destinationName)
{
    int disk;

    disk = pop(source);

    push(destination, disk);

    printf("\nMove Disk %d from %c to %c\n",
           disk, sourceName, destinationName);
}

/* Display all three rods */
void displayAll(struct Stack *A, struct Stack *B, struct Stack *C)
{
    printf("\nA : ");
    displayStack(A);

    printf("B : ");
    displayStack(B);

    printf("C : ");
    displayStack(C);
}

/* Recursive Tower of Hanoi */
void towerOfHanoi(int n,
                  struct Stack *source,
                  struct Stack *auxiliary,
                  struct Stack *destination,
                  char sourceName,
                  char auxiliaryName,
                  char destinationName)
{
    if (n == 1)
    {
        moveDisk(source, destination,
                 sourceName, destinationName);

        displayAll(source, auxiliary, destination);

        return;
    }

    towerOfHanoi(n - 1,
                 source,
                 destination,
                 auxiliary,
                 sourceName,
                 destinationName,
                 auxiliaryName);

    moveDisk(source, destination,
             sourceName, destinationName);

    displayAll(source, auxiliary, destination);

    towerOfHanoi(n - 1,
                 auxiliary,
                 source,
                 destination,
                 auxiliaryName,
                 sourceName,
                 destinationName);
}

int main()
{
    int n;

    struct Stack *A;
    struct Stack *B;
    struct Stack *C;

    printf("Enter number of disks: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Number of disks must be greater than 0\n");
        return 0;
    }

    /* Create three stacks */
    A = createStack();
    B = createStack();
    C = createStack();

    /* Push disks into source stack */
    for (int i = 1; i <= n; i++)
    {
        push(A, i);
    }

    printf("\nInitial\n");
    displayAll(A, B, C);

    /* Solve Tower of Hanoi */
    towerOfHanoi(n,
                 A,
                 B,
                 C,
                 'A',
                 'B',
                 'C');

    return 0;
}
