#ifndef LINKED_LIST_H
#define LINKED_LIST_H

/*
[x] newitem
[x] addfront
[x] addend
[x] lookup
[x] apply
[x] freeall
[x] delitem,
[x] copy
[x] merge
[x] split
[x] insertbefore
[x] insertafter
[x] reverseiter
[x] reverserecur
[x] generic typing
[x] testing
*/

typedef struct Nameval Nameval;
struct Nameval
{
    char    *name;
    void*   value;
    int     value_size;
    Nameval *next;
};

#define newitem(name, value) \
    newitem_(name, &(__typeof__(value)){value}, sizeof(value))

#define get_value(list, type) \
    (*(type *)list->value)

Nameval* newitem_(char* name, void* value, int value_size);
Nameval* addfront(Nameval* list, Nameval* newitem);
Nameval* addend(Nameval* list, Nameval* newitem);
Nameval* delitem(Nameval* list, const char* name);
Nameval* copy(Nameval* list);
Nameval* merge(Nameval* a, Nameval* b);
Nameval* split(Nameval* list);
Nameval* insertbefore(Nameval* list, const char* name, Nameval* newitem);
Nameval* insertafter(Nameval* list, const char* name, Nameval* newitem);
Nameval* reverseiter(Nameval* list);
Nameval* reverserecur(Nameval* list);

void     freeall(Nameval *list);
Nameval* lookup(Nameval* list, const char* name);
void     apply(Nameval* list, void (*fn)(Nameval*, void*), void* arg);
void     printnv(Nameval* p, void* arg);
void     inccounter(Nameval* p, void* arg);

#endif /* LINKED_LIST_H */

