#ifndef _GNU_SOURCE
#    define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* macro to define the operation (+, *, /) to avoid duplicated code
   usage example: a = b _OP_ c; */
#if !(defined _OP_)
#    define _OP_ +
#endif

/* macro to print the operation */
#if !(defined _OP_STRING_)
#    define _OP_STRING_ "add"
#endif

static long long timestamp();

int main(int argc, char *argv[])
{
    long long ts_start, ts_end;
    long long nseconds;

    /* we do not really care about the results of operations
       but we need to use it to avoid optimizing the loop away */
    double result;

    /* number of loop iterations */
    long long num_iter = 100000000;

    /* number of operations per iteration */
    long long ops_per_iter = 12;

    /* total number of operations */
    long long num_ops = ops_per_iter * num_iter;

    /* time per operation in nanoseconds */
    double time_per_op;
    double a,b,c,d,e,f,g,h,x,j,k,l ;
    double y = 1.0000001;
    a = b = c = d = e = f = g = h = x = j = k = l = 1.0 ;
    /* pipelining scenario */
    ts_start = timestamp();
    for (int i = 0; i < num_iter; i++) {
        /* TODO: perform 'ops_per_iter' pipeline-able operations */
        a = a _OP_ y;
        b = b _OP_ y;
        c = c _OP_ y;
        d = d _OP_ y;
        e = e _OP_ y;
        f = f _OP_ y;
        g = g _OP_ y;
        h = h _OP_ y;
        x = x _OP_ y;
        j = j _OP_ y;
        k = k _OP_ y;
        l = l _OP_ y;
       

    }
    ts_end = timestamp();

    result = a+b+c+d+e+f+g+h+x+j+k+l;

    nseconds    = (ts_end - ts_start);
    time_per_op = (double)nseconds / num_ops;

    printf("%s,%3d,%s,%f\n", _OP_STRING_, (char)result, "    pipelined", time_per_op);

    /* no pipelining scenario */
    ts_start = timestamp();
    for (int i = 0; i < num_iter; i++) {
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        a = a _OP_ y;
        
    }
    ts_end = timestamp();

    result = a; 
    nseconds    = (ts_end - ts_start);
    time_per_op = (double)nseconds / num_ops;

    printf("%s,%3d,%s,%f\n", _OP_STRING_, (char)result, "not pipelined", time_per_op);

    return EXIT_SUCCESS;
}

static long long timestamp()
{
    struct timespec ts;
    long long       timestamp;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    timestamp = ts.tv_sec * 1000000000LL + ts.tv_nsec;
    return timestamp;
}
