#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const size_t N_COUNT = 1u << 26;

static int cmp(const void *a, const void *b)
{
    size_t x = *(const size_t *)a;
    size_t y = *(const size_t *)b;

    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

static double now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void gen_sorted(size_t *n)
{
    for (size_t i = 0; i < N_COUNT; i++)
        n[i] = i;
}

static void gen_reverse(size_t *n)
{
    for (size_t i = 0; i < N_COUNT; i++)
        n[i] = N_COUNT - i;
}

static void gen_equal(size_t *n)
{
    for (size_t i = 0; i < N_COUNT; i++)
        n[i] = 42;
}

static void gen_random(size_t *n)
{
    for (size_t i = 0; i < N_COUNT; i++)
        n[i] = rand();
}

static void gen_organ_pipe(size_t *n)
{
    size_t mid = N_COUNT / 2;

    for (size_t i = 0; i < mid; i++)
        n[i] = i;

    for (size_t i = mid; i < N_COUNT; i++)
        n[i] = N_COUNT - i;
}

static void run_test(const char *name, size_t *base, size_t *work)
{
    memcpy(work, base, sizeof(size_t) * N_COUNT);

    double t0 = now();

    qsort(work, N_COUNT, sizeof(size_t), cmp);

    double t1 = now();

    printf("%-12s %.3f sec\n", name, t1 - t0);
}

int main(void)
{
    size_t *base = malloc(sizeof(*base) * N_COUNT);
    size_t *work = malloc(sizeof(*work) * N_COUNT);

    if (!base || !work)
    {
        perror("malloc");
        return 1;
    }

    srand(0);

    gen_random(base);
    run_test("random", base, work);

    gen_sorted(base);
    run_test("sorted", base, work);

    gen_reverse(base);
    run_test("reverse", base, work);

    gen_equal(base);
    run_test("equal", base, work);

    gen_organ_pipe(base);
    run_test("organ_pipe", base, work);

    free(base);
    free(work);

    return 0;
}

