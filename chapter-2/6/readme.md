Implement the necessary changes to `addname` and `delname` to delete 
items by marking deleted items as unused. How isolated is the rest of the program 
from this change? 

nvtab now has a free member that tracks how many free slots there is

delname now increment the free count when deleting and change Nameval.name to NULL

```c
int delname(const char* name)
{
    for (int i = 0; i < nvtab.nval; i++)
    {
        if (strcmp(nvtab.nameval[i].name, name) == 0)
        {
            nvtab.nameval[i].name = NULL;
            nvtab.nameval[i].value = 0;
            nvtab.free++;
            return 1;
        }
    }

    return 0;
}
```

addname now verifies if there is a free slot and use it first when adding a new name.

```c
int addname(Nameval newname)
{
    // initialization
    if (nvtab.nameval == NULL)
    {
        nvtab.nameval = malloc(NVINIT * sizeof(Nameval));
        if (nvtab.nameval == NULL)
            return -1;
        nvtab.max = NVINIT;
        nvtab.nval = 0;
        nvtab.free = 0;
    }
    // free slot
    else if (nvtab.free)
    {
        for (int i = 0; i < nvtab.nval; i++)
        {
            if (nvtab.nameval[i].name == NULL)
            {
                printf("free slot\n");
                nvtab.nameval[i].name = newname.name;
                nvtab.nameval[i].value = newname.value;
                nvtab.free--;
                return i;
            }
        }
        assert(!"should never reach here");
    }
    // growing
    else if (nvtab.nval >= nvtab.max)
    {
        Nameval *p = realloc(nvtab.nameval, (size_t)(nvtab.max * NVGROW) * sizeof(Nameval));
        if (p == NULL)
            return -1;
        nvtab.nameval = p;
        nvtab.max *= NVGROW;
    }

    nvtab.nameval[nvtab.nval] = newname;
    return nvtab.nval++;
}
'''

API behavior changes:
* indexing now is stable due to deleting an element does not shift the array. An helper function can also protect the user by "referencing" an invalid element, ie: int get_nameval(int id) returning -1;
* iteration over elements need to account for "holes" to not print/reference "freed" elements. One way to solver this is by exposing an "iterator" to the API.
* code cant assume that nvtab.nval is the current number of elements of the array, and should use nval - free instead. One way to solve this is to exposing an helper function to calculate it.


