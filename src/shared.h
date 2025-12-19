#ifndef SHARED_H
#define SHARED_H

#include <stdatomic.h>

#define DATA_SIZE 256
#define SHM_SIZE (sizeof(struct SharedData))

struct SharedData {
    int target;   
    int len; 
    char data[DATA_SIZE]; 
};

#endif