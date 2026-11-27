#include <iostream>
#include <fstream>
#include <omp.h>
 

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

void read(int i){

omp_set_lock(&s);
std::ofstream out("sample.txt");
out << i;
out.close();
omp_unset_lock(&s);
}

int main(){
    omp_init_lock(&s);
    #pragma omp parallel sections
    {
    #pragma omp section
    {
    for(int i = 1; i < 100; i++){
        read(i);
    }
}
    #pragma omp section
    {
    omp_set_lock(&s);
    std::ifstream in("sample.txt");
    int x = 0;
    in >> x;
    omp_unset_lock(&s);
    std::cout << x << "\n";
    }
}
    omp_destroy_lock(&s);

    return 0;
}