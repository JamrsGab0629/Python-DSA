#include <iostream>
#include <omp.h>
#include <fstream>

omp_lock_t s;
int readers = 0;
bool write = false;


void startRead(){
    
    while(true){
    omp_set_lock(&s);
    if(write == false){
        readers++;
        omp_unset_lock(&s);
        return;

    }
    omp_unset_lock(&s);
   
}
}
void endRead(){
    omp_set_lock(&s);
    readers--;
    omp_unset_lock(&s);
}

void startWrite(){
  
    while(true){
      omp_set_lock(&s);
    if(readers == 0 && write == false){
        write == true;
        omp_unset_lock(&s);
        return;
        }
    }
}

void endWrite(){
    omp_set_lock(&s);
    write = false;
    omp_unset_lock(&s);
}


