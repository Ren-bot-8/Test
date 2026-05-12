#include "statdata.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int StoreDump (const StatData* data, size_t count,const char* path){

    if (path == NULL)
        return -1;
    if(data == NULL && count > 0)
        return -1;

    FILE* fp = fopen(path, "wb");
    if ( fp == NULL)
        return -1;
    if(fwrite(&count,sizeof(count),1, fp) != 1){
        fclose(fp);
        return -1;
    }
    if ( fwrite(data,sizeof(StatData),count, fp) != count){
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

StatData* LoadDump( const char* path, size_t* count_return){

    *count_return = 0;
    if (path == NULL)
        return NULL;

    FILE* fp = fopen(path, "rb");
    if ( fp == NULL)
        return NULL;

    size_t count_row = 0;
    if ( fread(&count_row, sizeof(count_row), 1, fp) != 1){
        fclose(fp);
        return NULL;
    }

    StatData* date;
    if ( count_row > 0){
        date = malloc(count_row * sizeof(StatData));
        if (date == NULL){
            fclose(fp);
            return NULL;
        }
        if ( fread(date, sizeof(StatData), count_row, fp) != count_row){
            free(date);
            fclose(fp);
            return NULL;
        }
    } else {
        date = malloc(sizeof(StatData));
        if (date == NULL){
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    *count_return = count_row;
    return date;
}

static int cmp_id(const void *pa, const void *pb){
    long la = ((const StatData*)pa) ->id;
    long lb = ((const StatData*)pb) ->id;
    return (la > lb) - (la < lb);
}

StatData* JoinDump(const StatData* pa, size_t count_a, const StatData* pb, size_t count_b, size_t* count_return){
    *count_return = 0;
    size_t total  = count_a + count_b;
    if( total == 0){
        StatData* empty = malloc(sizeof(StatData));
        return empty;
    }

    StatData* united = malloc (total * sizeof(StatData));
    if (united == NULL)
        return NULL;

    memcpy(united,          pa,     count_a*sizeof(StatData));
    memcpy(united+count_a,  pb,     count_b*sizeof(StatData));

    qsort(united, total, sizeof(StatData), cmp_id);

    StatData* result = malloc(total * sizeof(StatData));
    if ( result == NULL){
        free(united);
        return NULL;
    }

    size_t curret = 0;
    for ( size_t i = 0; i < total;){
        result[curret] = united[i];
        size_t j = i + 1;
        while ( j < total && united[j].id == united[i].id) {
            result[curret].count += united[j].count;
            result[curret].cost += united[j].cost;
            if(!united[j].primary) result[curret].primary = 0;
            if ( united[j].mode > result[curret].mode) result[curret].mode = united[j].mode;
            j++;
        }
        curret++;
        i = j;
    }

    free(united);
    *count_return = curret;
    return result;

}

static int cmp_cost(const void *pa, const void *pb){
    float fa = ((const StatData*)pa) ->cost;
    float fb = ((const StatData*)pb) ->cost;
    return (fa - fb) - (fa < fb);
}

StatData* SortDump( StatData* data, size_t count ){
    if(data == NULL)
        return NULL;
    qsort(data, count, sizeof(StatData), cmp_cost);
    return data;
}


static void print_cost(float cost) {
    char buff[32];
    snprintf(buff, sizeof(buff), "%.3e", (double)cost);
    char *e = strchr(buff, 'e');
    if (e != NULL){
        if(e[2]== '0')
            memmove(&e[2], &e[3], strlen(&e[3])+1);
    }
    printf("%-12s", buff);

}

static void print_primary ( unsigned int primary){
    putchar ('0' + (primary & 1));
}

static void print_mode(unsigned int mode) {
    if (mode >= 2)
        print_mode(mode >> 1);
    putchar((mode & 1) ? '1' : '0');
}

void printDump(const StatData* data, size_t count) {
    if (data == NULL || count == 0)
        return;

    if (count > 10)
        count = 10;

    printf("%-12s %-8s %-12s %-8s %s\n", "id", "count", "cost", "primary", "mode");
    printf("------------|--------|------------|--------|----\n");

    for (size_t i = 0; i < count; i++) {
        printf("0x%-10lx", data[i].id);
        printf(" %-8d", data[i].count);
        printf(" ");
        print_cost(data[i].cost);
        printf(" ");
        printf(" %-8c", data[i].primary ? 'y' : 'n');
        printf(" ");
        print_mode(data[i].mode);
        printf("\n");
    }
}

