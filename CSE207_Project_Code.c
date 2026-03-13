#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 100


struct Customer {
    int id;
    int arrivalTime;
    int startTime;
    int serviceTime;
    int waitTime;
    int completionTime;
};

struct Queue {
    struct Customer data[MAX_CUSTOMERS];
    int front, rear;
};

struct Stack {
    struct Customer data[MAX_CUSTOMERS];
    int top;
};

struct SimulationStats {
    int totalCustomers;
    int totalWaitTime;
    int totalServiceTime;
    int maxWaitTime;
    int maxServiceTime;
    int totalIdleTime;
};

int currentTime = 0;
int customerCount = 0;
struct Queue q;
struct Stack serviceHistory;
struct SimulationStats stats;


void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isQueueEmpty(struct Queue *q) {
    return (q->front == -1 || q->front > q->rear);
}

int queueSize(struct Queue *q) {
    if (isQueueEmpty(q)) return 0;
    return q->rear - q->front + 1;
}

void enqueue(struct Queue *q, struct Customer c) {
    if (q->rear == MAX_CUSTOMERS - 1) {
        printf("Queue is full!\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->rear++;
    q->data[q->rear] = c;
}

struct Customer dequeue(struct Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue underflow!\n");
        struct Customer dummy = {-1, 0, 0, 0, 0, 0};
        return dummy;
    }
    return q->data[q->front++];
}


void initStack(struct Stack *s) {
    s->top = -1;
}

void push(struct Stack *s, struct Customer c) {
    if (s->top == MAX_CUSTOMERS - 1) {
        printf("Stack overflow!\n");
        return;
    }
    s->data[++s->top] = c;
}


void printCustomer(struct Customer c) {
    printf("Customer %2d | Arr: %2d | Start: %2d | Wait: %2d | Serv: %2d | Comp: %2d\n",
           c.id, c.arrivalTime, c.startTime, c.waitTime,
           c.serviceTime, c.completionTime);
}

void showCustomerServiceHistory() {
    printf("\n--- Customer Service History (Stack) ---\n");
    if (serviceHistory.top == -1) {
        printf("No customers have been served yet.\n");
        return;
    }
    for (int i = serviceHistory.top; i >= 0; i--) {
        printCustomer(serviceHistory.data[i]);
    }
}

void addCustomer() {
    struct Customer c;
    c.id = ++customerCount;
    c.arrivalTime = currentTime;
    c.startTime = 0;
    c.waitTime = 0;

    printf("Enter service time for Customer %d: ", c.id);
    scanf("%d", &c.serviceTime);

    enqueue(&q, c);
    printf("Customer %d added to queue at time %d.\n", c.id, c.arrivalTime);
}

void serveCustomer() {
    if (isQueueEmpty(&q)) {
        printf("No customers in queue!\n");
        return;
    }

    struct Customer c = dequeue(&q);

    if (currentTime < c.arrivalTime) {
        printf("Server idle from %d to %d\n", currentTime, c.arrivalTime);
        stats.totalIdleTime += (c.arrivalTime - currentTime);
        currentTime = c.arrivalTime;
    }

    c.startTime = currentTime;
    c.waitTime = c.startTime - c.arrivalTime;
    c.completionTime = c.startTime + c.serviceTime;
    currentTime += c.serviceTime;

    printf("\n--- Customer Served ---\n");
    printCustomer(c);
    printf("Queue Left: %d\n", queueSize(&q));

    push(&serviceHistory, c);

    stats.totalCustomers++;
    stats.totalWaitTime += c.waitTime;
    stats.totalServiceTime += c.serviceTime;

    if (c.waitTime > stats.maxWaitTime) stats.maxWaitTime = c.waitTime;
    if (c.serviceTime > stats.maxServiceTime) stats.maxServiceTime = c.serviceTime;
}

void showStatistics() {
    printf("\n--- Simulation Statistics ---\n");
    printf("Total Customers Served : %d\n", stats.totalCustomers);

    if (stats.totalCustomers > 0) {
        printf("Average Wait Time      : %.2f\n", (float)stats.totalWaitTime / stats.totalCustomers);
        printf("Average Service Time   : %.2f\n", (float)stats.totalServiceTime / stats.totalCustomers);
        printf("Max Wait Time          : %d\n", stats.maxWaitTime);
        printf("Max Service Time       : %d\n", stats.maxServiceTime);
    }

    printf("Total Idle Time of Server: %d\n", stats.totalIdleTime);
    printf("Current Time           : %d\n", currentTime);
}

void resetSimulation() {
    initQueue(&q);
    initStack(&serviceHistory);
    stats.totalCustomers = 0;
    stats.totalWaitTime = 0;
    stats.totalServiceTime = 0;
    stats.maxWaitTime = 0;
    stats.maxServiceTime = 0;
    stats.totalIdleTime = 0;
    customerCount = 0;
    currentTime = 0;

}


int main() {
    initQueue(&q);
    initStack(&serviceHistory);
    resetSimulation();

    int choice;
    while (1) {
        printf("\n--- Queue Simulator Menu ---\n");
        printf("1. Add New Customer\n");
        printf("2. Serve Customer\n");
        printf("3. Show Statistics\n");
        printf("4. Show Customer Service History\n");
        printf("5. Reset Simulation (New Day)\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addCustomer();
                break;
            case 2:
                serveCustomer();
                break;
            case 3:
                showStatistics();
                break;
            case 4:
                showCustomerServiceHistory();
                break;
            case 5:
                resetSimulation();
                break;
            case 6:
                printf("Exiting simulator. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
