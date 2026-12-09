#include "linked_list.h"

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

typedef struct Test Test;
struct Test
{
    char *name;
    bool (*fun)(void);
};

bool reverserecur_reverse_list(void)
{
    Nameval* list = NULL;
    list = addend(list, newitem("dummy_a", 0));
    list = addend(list, newitem("dummy_b", 0));

    list = reverserecur(list);

    bool is_reverse = list &&
        strcmp(list->name, "dummy_b") == 0 &&
        strcmp(list->next->name, "dummy_a") == 0;

    freeall(list);

    return is_reverse;
}

bool reverseiter_reverse_list(void)
{
    Nameval* list = NULL;
    list = addend(list, newitem("dummy_a", 0));
    list = addend(list, newitem("dummy_b", 0));

    list = reverseiter(list);

    bool is_reverse = list &&
        strcmp(list->name, "dummy_b") == 0 &&
        strcmp(list->next->name, "dummy_a") == 0;

    freeall(list);

    return is_reverse;
}

bool insertafter_target_exists(void)
{
    char* target        = "a";
    char* after_target = "after_a";

    Nameval* list = NULL;
    list = addend(list, newitem(target, 0));
    list = addend(list, newitem("dummy", 0));

    list = insertafter(list, target, newitem(after_target, 0));

    Nameval* n = lookup(list, target);
    bool is_after = n->next && (strcmp(n->next->name, after_target) == 0);

    freeall(list);

    return is_after;
}

bool insertbefore_target_exists(void)
{
    char* target        = "a";
    char* before_target = "before_a";

    Nameval* list = NULL;
    list = addend(list, newitem("dummy", 0));
    list = addend(list, newitem(target, 0));

    list = insertbefore(list, target, newitem(before_target, 0));

    Nameval* n = lookup(list, before_target);

    bool is_correct_name = strcmp(n->name, before_target) == 0;
    bool is_before = n->next && (strcmp(n->next->name, target) == 0);

    freeall(list);

    return is_correct_name && is_before;
}

bool split_split_in_half(void)
{
    const int expected_sum   = 13;
    const int expected_a_len = expected_sum / 2 + expected_sum % 2;
    const int expected_b_len = expected_sum / 2;

    Nameval* a = NULL;
    for (int i = 0; i < expected_sum; i++)
        a = addend(a, newitem("foo", i));

    Nameval* b = split(a);

    int a_len = 0;
    apply(a, inccounter, &a_len);

    int b_len = 0;
    apply(b, inccounter, &b_len);

    freeall(a);
    freeall(b);

    return
        (a_len == expected_a_len) &&
        (b_len == expected_b_len) &&
        (a_len + b_len == expected_sum);
}

bool merge_combine_lists(void)
{
    int a_len = 5;
    Nameval* a = NULL;
    for (int i = 0; i < a_len; i++)
        a = addend(a, newitem("foo", 100));

    int b_len = 6;
    Nameval* b = NULL;
    for (int i = 0; i < b_len; i++)
        b = addend(b, newitem("bar", 100));

    int c_len = 0;
    Nameval* c = merge(a, b);
    apply(c, inccounter, &c_len);

    freeall(a);
    freeall(b);
    freeall(c);

    return c_len == (a_len + b_len);
}

bool copy_creates_equal(void)
{
    Nameval* a = NULL;
    a = addend(a, newitem("foo", 123));
    a = addend(a, newitem("bar", 123));

    Nameval* b = copy(a);

    int counter_a = 0;
    apply(a, inccounter, &counter_a);

    int counter_b = 0;
    apply(b, inccounter, &counter_b);

    freeall(a);
    freeall(b);

    return counter_a == counter_b;
}

bool delitem_missing_ignore(void)
{
    Nameval* list = NULL;

    list = addend(list, newitem("foo", 123));
    list = addend(list, newitem("bar", 123));

    int counter_before = 0;
    apply(list, inccounter, &counter_before);

    list = delitem(list, "baz");

    int counter_after = 0;
    apply(list, inccounter, &counter_after);

    freeall(list);

    return counter_before == counter_after;
}

bool delitem_delete_item(void)
{
    Nameval* list = NULL;

    list = addend(list, newitem("foo", 123));
    list = addend(list, newitem("bar", 123));

    int counter_before = 0;
    apply(list, inccounter, &counter_before);

    list = delitem(list, "foo");

    int counter_after = 0;
    apply(list, inccounter, &counter_after);

    freeall(list);

    return (counter_before - counter_after) == 1;
}

bool inccounter_increments(void)
{
    Nameval* list = NULL;
    int expected_counter = 5;

    for (int i = 0; i < expected_counter; i++)
        list = addend(list, newitem("foo", i));

    int counter = 0;
    apply(list, inccounter, &counter);

    freeall(list);

    return counter == expected_counter;
}

bool lookup_missing_ret_null(void)
{
    Nameval* list = NULL;
    list = addend(list, newitem("foo", 123));

    Nameval *n = lookup(list, "bar");
    bool null_node = n == NULL;

    freeall(list);

    return null_node;
}

bool lookup_ret_node(void)
{
    char* expected_name = "bar";
    int expected_val  = 123;
    
    Nameval* list = NULL;
    list = addend(list, newitem(expected_name, expected_val));

    Nameval *n = lookup(list, expected_name);

    bool found_node = n != NULL;

    freeall(list);

    return found_node;
}

bool addend_add_item(void)
{
    char* expected_name = "bar";
    int   expected_val  = 123;

    Nameval *list = NULL;
    list = addend(list, newitem(expected_name, expected_val));
    list = addend(list, newitem("foo", 1));
    
    bool correct_name = strcmp(list->name, expected_name) == 0;
    bool correct_val  = get_value(list, int) == expected_val;

    freeall(list);

    return correct_name && correct_val;
}

bool addfront_add_item(void)
{
    char* expected_name = "bar";
    int   expected_val  = 123;

    Nameval *list = NULL;
    list = addfront(list, newitem("foo", 1));
    list = addfront(list, newitem(expected_name, expected_val));
    
    bool correct_name = strcmp(list->name, expected_name) == 0;
    bool correct_val  = get_value(list, int) == expected_val;

    freeall(list);

    return correct_name && correct_val;
}

static Test tests[] = {
    {"addfront_add_item",          addfront_add_item},
    {"addend_add_item",            addend_add_item},
    {"lookup_ret_node",            lookup_ret_node},
    {"lookup_missing_ret_null",    lookup_missing_ret_null},
    {"inccounter_increments",      inccounter_increments},
    {"delitem_delete_item",        delitem_delete_item},
    {"delitem_missing_ignore",     delitem_missing_ignore},
    {"copy_creates_equal",         copy_creates_equal},
    {"merge_combine_lists",        merge_combine_lists},
    {"split_split_in_half",        split_split_in_half},
    {"insertbefore_target_exists", insertbefore_target_exists},
    {"insertafter_target_exists",  insertafter_target_exists},
    {"reverseiter_reverse_list",   reverseiter_reverse_list},
    {"reverserecur_reverse_list",  reverserecur_reverse_list},
};

int main(void)
{
    for (int i = 0; i < ARRAY_LEN(tests); i++)
    {
        bool pass = tests[i].fun();
        if (pass)
            printf("\033[32m[pass]\033[0m -- %s\n", tests[i].name);
        else
            printf("\033[31m[fail]\033[0m -- %s\n", tests[i].name);
    }

    return 0;
}

