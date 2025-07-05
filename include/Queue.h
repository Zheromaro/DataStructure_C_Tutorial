

typedef struct Element Element;
typedef struct Queue Queue;

Queue *NewQueue();
void enqueue(Queue *q, int newNumber);
int dequeue(Queue *queue);
void PrintQueue(Queue *q);