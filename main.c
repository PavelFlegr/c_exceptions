#include <stdio.h>
#include <setjmp.h>

#define try int err = setjmp(buf[buf_i++]); if(err == 0)
#define catch else
#define throw(err) longjmp(buf[--buf_i], err)

int buf_i = 0;

jmp_buf buf[1000];

int test2() {
    throw(13);
    return 1;
}

int test(int a) {
    if (a == 13) {
        throw(12);
    }
    try return test2();
    catch return 9;
}

int main() {
    printf("hello\n");
    
    try {
        int x = test(1);
        throw(41);
        printf("%i\n", x);
    }
    catch printf("got error %i\n", err);
    
    printf("finished\n");
}

