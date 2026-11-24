#include <fstream>
#include <omp.h>
#include <iostream>

omp_lock_t s;

void writer(int d){

    omp_set_lock(&s);
    std::ofstream out("sample.txt");

    out << d;
    out.close();
    omp_unset_lock(&s);

    std::cout << "Read: " << d;



}
void reader(int d){
    omp_set_lock(&s);
    std::ifstream in("sample.txt");
    in >> d;
    in.close();
    omp_unset_lock(&s);

    std::cout << "Write: " << d;
}


int main(){

    omp_init_lock(&s);


    #pragma omp parallel sections
    {
        
        #pragma omp section
        {
            for(int i = 0; i < 100; i++){
                reader(i);
            }
        }
        #pragma omp section
        {
            for(int i = 0; i < 100; i++){
                writer(i);
            }
        }



    }

    omp_destroy_lock(&s);
    return 0;
}


