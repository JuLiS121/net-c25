#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool test_dummy(){
    return true;
}

int main(int argc, char *argv[]){
    if(argc == 1){
        return EXIT_FAILURE;
    }

    bool ok = false;
    if(strcmp("dummy",argv[1]) == 0){
        ok = test_dummy();
    }else{
        exit(EXIT_FAILURE);
    }
    if(ok){
        fprintf(stderr, "Test %s returned succes!\n", argv[1]);
        return EXIT_SUCCESS;
    }else{
        fprintf(stderr, "Test %s returned failure!\n", argv[1]);
        return EXIT_FAILURE;
    }
}