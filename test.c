#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include "statdata.h"


/*______________________________________________________________________________________________________*/
/*____________________________________Константы для путей файлов _______________________________________*/
/*______________________________________________________________________________________________________*/


const char* path_a = "/tmp/sd_a.bin";
const char* path_b = "/tmp/sd_b.bin";
const char* path_out = "/tmp/sd_out.bin";

static int tests_passed = 0;
static int tests_run = 0;


static int equal_arr_date(const StatData* pa, size_t count_a, const StatData* pb, size_t count_b){
    if ( count_a != count_b)
        return 0;
    
    for ( size_t i = 0; i < count_a; i++){
        if (pa[i].id != pb[i].id)
            return 0;
        if (pa[i].count != pb[i].count)
            return 0;
        if ( fabsf(pa[i].cost - pb[i].cost) > 1e-6)
            return 0;
        if (pa[i].primary != pb[i].primary)
            return 0;
        if (pa[i].mode != pb[i].mode)
            return 0;
    } 
    return 1;   
}


static void case_run(const char *name, const StatData* pa, size_t count_a, const StatData* pb, size_t count_b, 
                        const StatData* exp, size_t count_exp){

    tests_run++;                       
    
    if ( StoreDump(pa, count_a,path_a) != 0){
        fprintf(stderr," Error test - %s\n", name);
        return;
    }

    if ( StoreDump(pb, count_b,path_b) != 0){
        fprintf(stderr," Error test - %s\n", name);
        return;
    }

    char cmd[1024];

    snprintf(cmd, sizeof(cmd), "./merger %s %s %s > /dev/null", path_a, path_b, path_out);
    int res_cmd = system(cmd);
    if ( res_cmd != 0){
        fprintf(stderr," Error system call : %d\n", res_cmd);
        return;
    }

    size_t count_comp = 0;
    StatData* pcomp = LoadDump(path_out, &count_comp);
    if ( pcomp == NULL){
        fprintf(stderr, "Error! LoadDump result date!\n");
        free(pcomp);
        return;
    }
    
    if (!equal_arr_date(pcomp,count_comp,exp,count_exp)){
        fprintf(stderr, "Error! The date structures different!\n");
        free(pcomp);
        return;
    }

    free(pcomp);
    printf("Test %s succeful!\n", name);
    tests_passed++;
    return ;
}



static void test_case_basic(void)
{
    const StatData a[] = {
        {.id = 90889, .count = 13,   .cost = 3.567f,   .primary = 0, .mode = 3},
        {.id = 90089, .count = 1,    .cost = 88.90f,   .primary = 1, .mode = 0},
    };
    const StatData b[] = {
        {.id = 90089, .count = 13,   .cost = 0.011f,   .primary = 0, .mode = 2},
        {.id = 90189, .count = 1000, .cost = 1.00003f, .primary = 1, .mode = 2},
    };
    const StatData expected[] = {
        {.id = 90189, .count = 1000, .cost = 1.00003f, .primary = 1, .mode = 2},
        {.id = 90889, .count = 13,   .cost = 3.567f,   .primary = 0, .mode = 3},
        {.id = 90089, .count = 14,   .cost = 88.911f,  .primary = 0, .mode = 2},
    };
    case_run("case_basic", a, 2, b, 2, expected, 3);
}

static void test_empty_both(void)
{
    const StatData expected[] = {};
    case_run("case_empty_both", NULL, 0, NULL, 0, expected, 0);
}

static void test_empty_a(void)
{
    const StatData b[] = {
        {.id = 1, .count = 5, .cost = 2.0f, .primary = 1, .mode = 1},
    };
    const StatData expected[] = {
        {.id = 1, .count = 5, .cost = 2.0f, .primary = 1, .mode = 1},
    };
    case_run("case_empty_a", NULL, 0, b, 1, expected, 1);
}

static void test_no_overlap(void)
{
    const StatData a[] = {
        {.id = 1, .count = 1, .cost = 1.0f, .primary = 1, .mode = 1},
    };
    const StatData b[] = {
        {.id = 2, .count = 2, .cost = 2.0f, .primary = 1, .mode = 2},
    };
    const StatData expected[] = {
        {.id = 1, .count = 1, .cost = 1.0f, .primary = 1, .mode = 1},
        {.id = 2, .count = 2, .cost = 2.0f, .primary = 1, .mode = 2},
    };
    case_run("case_no_overlap",a, 1, b, 1, expected, 2);
}

static void test_duplicates_within_same_array(void)
{
    const StatData a[] = {
        {.id = 10, .count = 1, .cost = 1.0f, .primary = 1, .mode = 1},
        {.id = 10, .count = 2, .cost = 1.0f, .primary = 0, .mode = 2},
    };
    const StatData b[] = {};
    const StatData expected[] = {
        {.id = 10, .count = 3, .cost = 2.0f, .primary = 0, .mode = 2},
    };
    case_run("case_dup_within_array",a, 2, b, 0, expected, 1);
}

static void test_primary_merge(void)
{
    const StatData a[] = {
        {.id = 5, .count = 1, .cost = 0.5f, .primary = 1, .mode = 1},
    };
    const StatData b[] = {
        {.id = 5, .count = 1, .cost = 0.5f, .primary = 1, .mode = 1},
    };
    const StatData expected[] = {
        {.id = 5, .count = 2, .cost = 1.0f, .primary = 1, .mode = 1},
    };
    case_run("case_primary_both_1", a, 1, b, 1, expected, 1);
}

static void test_mode_max(void)
{
    const StatData a[] = {
        {.id = 7, .count = 0, .cost = 0.0f, .primary = 1, .mode = 5},
    };
    const StatData b[] = {
        {.id = 7, .count = 0, .cost = 0.0f, .primary = 1, .mode = 3},
    };
    const StatData expected[] = {
        {.id = 7, .count = 0, .cost = 0.0f, .primary = 1, .mode = 5},
    };
    case_run("case_mode_max", a, 1, b, 1, expected, 1);
}

// ─── main ─────────────────────────────────────────────────────────────────────

int main(void)
{
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    test_case_basic();
    test_empty_both();
    test_empty_a();
    test_no_overlap();
    test_duplicates_within_same_array();
    test_primary_merge();
    test_mode_max();

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) * 1e-9;

    printf("\n%d/%d tests passed in %.3f ms\n", tests_passed, tests_run, elapsed * 1000.0);

    return tests_passed == tests_run ? 0 : 1;
}