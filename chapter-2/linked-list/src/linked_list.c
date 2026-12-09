#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// NOTE: for simplicity, this code is not managing
//       memory for the "name" of the node.

Nameval *newitem_(char *name, void* value, int value_size)
{
    void* mem = malloc(sizeof(Nameval) + value_size);
    if (!mem)
        return NULL;

    Nameval* new = mem;

    new->value   = mem + sizeof(Nameval);
    memcpy(new->value, value, value_size);

    new->name  = name;
    new->next  = NULL;

    return new;
}

Nameval *addend(Nameval *list, Nameval *newitem)
{
    if (list == NULL)
        return newitem;

    Nameval* p;
    for (p = list; p->next; p = p->next);

    p->next = newitem;
    return list;
}

Nameval *addfront(Nameval *list, Nameval *newitem)
{
    newitem->next = list;
    return newitem;
}

Nameval *delitem(Nameval* list, const char* name)
{
    Nameval* prev = NULL;
    for (Nameval* p = list; p; p = p->next)
    {
        if (strcmp(p->name, name) == 0)
        {
            // case for item at head
            if (prev == NULL)
                list = p->next;
            else
                prev->next = p->next;

            free(p);
            return list;
        }

        prev = p;
    }

    return list;
}

Nameval *copy(Nameval* list)
{
    Nameval* result = NULL;
    for (Nameval* p = list; p; p = p->next)
        result = addend(result, newitem(p->name, p->value));

    return result;
}

Nameval *merge(Nameval* a, Nameval* b)
{
    Nameval* copy_a = copy(a);
    Nameval* copy_b = copy(b);

    copy_a = addend(copy_a, copy_b);

    return copy_a;
}

Nameval* split(Nameval* list)
{
    if (list == NULL)
        return NULL;

    // hare and tortoise algorithm
    Nameval* slow = list;
    Nameval* fast = list;

    while (slow && fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    Nameval* result = slow->next;
    slow->next = NULL;

    return result;
}

Nameval* insertbefore(Nameval* list, const char* name, Nameval* newitem)
{
    Nameval* prev = NULL;

    for (Nameval* p = list; p; p = p->next)
    {
        if (strcmp(p->name, name) == 0)
        {
            // to insert is at head
            if (prev == NULL)
            {
                newitem->next = p;
                return newitem;
            }
            else
            {
                prev->next = newitem;
                newitem->next = p;
                return list;
            }
        }
        prev = p;
    }

    // NOTE: couldnt find where to insert,
    //       so fallback to insert at front
    //       of list
    return addfront(list, newitem);
}

Nameval* insertafter(Nameval* list, const char* name, Nameval* newitem)
{
    for (Nameval* p = list; p; p = p->next)
    {
        // found match
        if (strcmp(p->name, name) == 0)
        {
            newitem->next = p->next;
            p->next = newitem;
            return list;
        }
    }

    // fallback to add to end if no match
    return addend(list, newitem);
}

Nameval* reverseiter(Nameval* list)
{
    if (list == NULL)
        return NULL;

    Nameval* prev = NULL;

    while (list->next)
    {
        Nameval* next = list->next;
        list->next = prev;
        prev = list;
        list = next;
    }

    list->next = prev;

    return list;
}

Nameval* reverserecur_(Nameval* list, Nameval* prev)
{
    if (list->next == NULL)
    {
        list->next = prev;
        return list;
    }

    Nameval* next = list->next;
    list->next = prev;
    prev = list;
    return reverserecur_(next, prev);
}

Nameval* reverserecur(Nameval* list)
{
    if (list == NULL)
        return NULL;

    Nameval* prev = NULL;
    return reverserecur_(list, prev);
}

Nameval *lookup(Nameval *list, const char *name)
{
    for (; list; list = list->next)
    {
        if (strcmp(list->name, name) == 0)
            return list;
    }

    return NULL;
}

void apply(Nameval *list, void (*fn)(Nameval*, void*), void *arg)
{
    for (; list; list = list->next)
        fn(list, arg);
}

void printnv(Nameval* p, void* arg)
{
    char* fmt = arg;
    printf(fmt, p->name, p->value);
}

void inccounter(Nameval* p, void* arg)
{
    int* counter = arg;
    (*counter)++;
}

void freeall(Nameval *list)
{
    while (list)
    {
        Nameval *tmp = list;
        list = list->next;
        free(tmp);
    }
}

