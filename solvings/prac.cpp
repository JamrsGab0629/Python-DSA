#include <iostream>
#include <omp.h>
#include <string>
#include <sstream>
#include <fstream>
omp_lock_t s;
void writer(int d){

    int n = 100;
    std::string piece = std::to_string(d) + " ";
    std::string text;
    
    text.reserve(n * piece.size());
    for(int i = 0; i < n; i++) text += piece;

    omp_set_lock(&s);
    std::ofstream out("sample.txt");
    out << text;
    out.close();
    omp_unset_lock(&s);
    

}

void reader(int d){

    
}
