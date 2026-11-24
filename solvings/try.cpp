#include <iostream>
#include <omp.h>

const int N = 4;
const int MEALS = 3;

int main(){
    omp_lock_t fork[N];
    for(int i = 0; i < N; i++) omp_init_lock(&fork[i]);

    #pragma omp parallel num_threads(omp_get_thread_num())
    {
    int me = omp_get_thread_num();
    int left = me;
    int right = (left + 1) % N;
    
    for(int meals = 0; meals <= MEALS; meals++){
        if (me % 2 == 0){
            omp_set_lock(&fork[left]);
            omp_set_lock(&fork[right]);

        }else if (me % 2 == 1){
            omp_set_lock(&fork[right]);
            omp_set_lock(&fork[left]);
        }

        #pragma omp critical
        std::cout << "Philosophers " << me << " Eat " << meals << "\n";

        omp_unset_lock(&fork[left]);
        omp_unset_lock(&fork[right]);


    }

    }

    for(int i = 0; i < N; i++) omp_destroy_lock(&fork[i]);
}
