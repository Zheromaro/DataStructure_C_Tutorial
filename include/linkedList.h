

typedef struct Node Node;
struct Node
{
    int number;
    Node *next;
};
typedef struct LinkedList LinkedList;
struct LinkedList
{
    Node *first;
    int size;
};

LinkedList *NewList();
void Add(LinkedList *list, int newNumber);
void AddIn(LinkedList *list, int newNumber, int celNum);
void AddBottom (LinkedList *list, int newNumber);
void Remove(LinkedList *list);
void RemoveIn(LinkedList *list, int cellNum);
void RemoveLast(LinkedList *list);
void RemoveAll(LinkedList *list);
void PrintList(LinkedList *list);
Node *FindNode(LinkedList *list, int value);
Node *CreatNode(int value);
