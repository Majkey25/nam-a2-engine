#define _POSIX_C_SOURCE 200809L
#include "namb_reader.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>

extern namb_status_t stock_verify_crc(const void*, size_t);
typedef namb_status_t (*verify_fn)(const void*, size_t);
static volatile int sink;
static int cmp(const void *p, const void *q) {
    double a=*(const double*)p,b=*(const double*)q;
    return (a>b)-(a<b);
}
static double ns(void){
    struct timespec t;
    assert(clock_gettime(CLOCK_MONOTONIC,&t)==0);
    return 1e9*t.tv_sec+t.tv_nsec;
}
int main(int argc,char **argv){
    unsigned char buf[65536];
    verify_fn fns[]={stock_verify_crc,namb_verify_crc};
    assert(argc>=3);
    for(int file=1;file<argc;++file){
        FILE *f=fopen(argv[file],"rb"); assert(f);
        unsigned char *p=buf+1;
        size_t n=fread(p,1,sizeof(buf)-1,f); assert(feof(f)); fclose(f);
        assert(n>32);
        for(int v=0;v<=1;++v){
            assert(fns[v](p,n)==NAMB_OK);
            assert(fns[v](p,n-1)==NAMB_ERR_TRUNCATED);
            assert(fns[v](p,n+1)==NAMB_OK);
            assert(fns[v](NULL,n)==NAMB_ERR_SIZE);
            assert(fns[v](p,31)==NAMB_ERR_SIZE);
        }
        for(unsigned j=0;j<256;j++){
            size_t pos=j<32?j:(j*7907u)%n;
            p[pos]^=(unsigned char)(1u<<(j%8));
            namb_status_t v=stock_verify_crc(p,n);
            assert(v!=NAMB_OK && v==namb_verify_crc(p,n));
            p[pos]^=(unsigned char)(1u<<(j%8));
        }
        if(file>2)continue;
        double times[2][81],ratios[81];
        int calls=n>10000?5:30;
        for(int i=-4;i<81;i++){
            for(int j=0;j<2;j++){
                int v=(j+i+4)&1;double t=ns();
                for(int rep=0;rep<calls;rep++)sink=fns[v](p,n);
                double elapsed=(ns()-t)/calls;
                assert(sink==NAMB_OK && elapsed>0);
                if(i>=0)times[v][i]=elapsed;
            }
            if(i>=0)ratios[i]=times[0][i]/times[1][i];
        }
        qsort(times[0],81,sizeof(double),cmp);
        qsort(times[1],81,sizeof(double),cmp);
        qsort(ratios,81,sizeof(double),cmp);
        printf("MEASURE bytes=%zu old_ns=%.0f new_ns=%.0f p95_ns=%.0f/%.0f paired_speedup=%.3f p10=%.3f p90=%.3f\n",n,times[0][40],times[1][40],times[0][76],times[1][76],ratios[40],ratios[8],ratios[72]);
    }
    printf("VERIFIED files=%d changes=%d\n",argc-1,256*(argc-1));
    return 0;
}
