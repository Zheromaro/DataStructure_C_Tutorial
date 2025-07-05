
typedef struct Element Element;
typedef struct List List;

List *NewList();
void Release(List *list);
void Add(List *list, int newNumber);
void AddIn(List *list, int newNumber, int celNum);
void Remove(List *list);
void RemoveIn(List *list, int cellNum);
void PrintList(List *list);
int  GetSize(List *list);