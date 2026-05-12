#include <stdio.h>
#include <stdlib.h>
#include "statdata.h"

int main(int argc, char *argv[]){
    if ( argc != 4){
        fprintf(stderr, "Usage: %s <file_a> <file_b> <output\n", argv[0]);
        return 1;
    }

    size_t count_a = 0, count_b = 0, count_result = 0;

    StatData* pa = LoadDump(argv[1], &count_a);
    if ( pa == NULL){
        fprintf(stderr, "Error! First file %s not read!\n", argv[1]);
        free(pa);
        return 1;
    }

     StatData* pb = LoadDump(argv[2], &count_b);
    if ( pb == NULL){
        fprintf(stderr, "Error! Second file %s not read!\n", argv[2]);
        free(pb);
        return 1;

    }

    StatData* result = JoinDump(pa, count_a, pb, count_b, &count_result);
    if (result == NULL){
        fprintf(stderr, " Error! JoinDump!\n");
        return 1;
    }
    
    free(pa);
    free(pb);

    SortDump(result,count_result);
    printDump(result, count_result);

    if (StoreDump(result,count_result,argv[3]) != 0){
        fprintf(stderr, "Error! StoreDump not write in %s\n", argv[3]);
        return 1;
    }
    free(result);
    return 0;

}

