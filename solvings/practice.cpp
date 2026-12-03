#include <iostream>
#include <omp.h>
#include <sstream>
#include <string>
#include <climits>
#include <fstream>
#include <algorithm>


omp_lock_t s;

int counts(std::string &text){
    std::istringstream numbers(text);
    int count = 0;
    int x;
    while(numbers >> x){
        count++;
    }



    return count;
}
long long sum(std::string &text){
    std::istringstream numbers(text);
    long long sum = 0;
    int x;
    while(numbers >> x){
        sum += x;
    }
    return sum;
}


void writer(int d){
    std::string piece = std::to_string(d) + " ";
    std::string text;
    int n = 2000000;
    text.reserve(n * piece.size());
    for(int i = 0; i < n; i++){
        text += piece;
    }
    omp_set_lock(&s);
    std::ofstream out("sample.txt");
    out << text;
    out.close();
    omp_unset_lock(&s);
    
}

int reader(int d){
    
    std::string text;
    omp_set_lock(&s);
    std::ifstream in("sample.txt",std::ios::binary | std::ios::ate);
    std::streamsize size = in.tellg();
    in.seekg(0);
    text.resize(size);
    in.read(&text[0],size);
    in.close();
    omp_unset_lock(&s);
    

    
    return counts(text);

}


int main(){
    omp_init_lock(&s);
    writer(0);
    double t1 = omp_get_wtime();
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            for(int i = 0; i < 100; i++){
                writer(i);
            }
        }
        #pragma omp section
        {
            for(int i = 0; i < 200; i++){
                int result = reader(i);
                if(result != 200000) std::cout << "The result is not 100 " << std::endl;
            }
        }
    }
    std::cout << "The time is " <<  omp_get_wtime() - t1 << std::endl;
    omp_destroy_lock(&s);
    return 0;
}