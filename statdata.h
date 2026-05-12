#ifndef STATDATA_H
#define STATDATA_H

#include <stddef.h>

typedef struct StatData {
    long id;
    int count;
    float cost;
    unsigned int primary : 1 ;
    unsigned int mode : 3;
} StatData;



int StoreDump (const StatData* date, size_t count,const char* path);

StatData* LoadDump( const char* path, size_t* count_return);

void printDump(const StatData* date, size_t count);

StatData* JoinDump(const StatData* pa, size_t count_a, const StatData* pb, size_t count_b, size_t* count_return);

StatData* SortDump( StatData* date, size_t count );

#endif
