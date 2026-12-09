
I wrote a simple bench that takes 10k english unsorted words and build a tree with them.
Then I ran the bench multiple times looking up for every word into the tree both recursively and iteratively.

Code snippet:

```c
/// ... code to build the tree and the word list omitted

const int bench_count = 10;
int64_t timings[bench_count] = {};

for (int t = 0; t < bench_count; t++)
{
    int64_t start_time = get_time_ms();
    // we lookup all the word and also 10k dummy's 
    // lookups(should ret NULL)
    // using volatile to try to keep the compiler to optimize the call away;
    for (int i = 0; i < words.count + 10000; i++)
    {
        volatile Nameval* sink = lookup(root, get_word(&words, i));
        if (sink)
            sink->value = i;
    }

    int64_t end_time = get_time_ms();
    timings[t] = end_time - start_time;
}
```

The results are very similar, with iterative version winning by 2ms on my machine.
The overhead of recursion is negligible due to the nature of a tree to be cache-unfriendly.
Would be interesting to see the performance of a flat sorted array of words using binary-search to keep the amortized lookup.

