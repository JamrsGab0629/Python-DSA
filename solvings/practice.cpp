#include <iostream>
#include <omp.h>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <climits>

omp_lock_t s;
const int N = 200000;
long long sumNumbers(const std::string &text){
    std::istringstream numbers(text);
    long long total = 0;
    int x;

    while(numbers >> x){
        total += x;
    }


    return total;

}

int countNums(const std::string &text){
    std::istringstream numbers(text);
    int count = 0;
    int x;

    while(numbers >> x){
        count++;
    }


    return count;

}


void minMax(std::string &text,int &largest,int &smallest){
    std::istringstream numbers(text);

    largest = INT_MAX;
    smallest = INT_MIN;
    int x;
    while (numbers >> x)
    {
        if(x > largest) largest = x;
        if(x < smallest) smallest = x;
    }
    
}
void writer(int d){
    std::string piece = std::to_string(d) + " ";
    std::string text;

    text.reserve(N * piece.size());
    for(int i = 0; i < N; i++){
        text += piece;
    }   
    omp_set_lock(&s);
    std::ofstream out("sample.txt");
    out << text;
    out.close();
    omp_unset_lock(&s);

}

int reader(){
    std::string text;
    omp_set_lock(&s);
    std::ifstream in("sample.txt",std::ios::binary | std::ios::ate);
    std::streamsize size = in.tellg();
    in.seekg(0);
    text.resize(size);

    in.read(&text[0],size);
    in.close();

    omp_unset_lock(&s);

    // return std::count(text.begin(),text.end() , ' ');

    return sumNumbers(text);

}


int main(){
omp_init_lock(&s);
  writer(0);

  double start = omp_get_wtime();
#pragma omp parallel sections
{
    #pragma omp section
    {
        for(int i = 0; i < 100; i++){
            writer(i);
        }
    }
    // #pragma omp section
    // {
    //     for(int i = 0; i < 200; i++){
    //         int result = reader();
    //         if(result != 200){
    //             std::cout << "The result was not 200" << result << "\n";
               
    //         }
    //     }
    // }
}
#pragma omp parallel for
for (int i = 0; i < 100; i++) {
    int result = reader();
    std::cout << "The results " << result << std::endl;
    
}

 double end = omp_get_wtime();
    std::cout << "total time: " << end - start << " s\n";



    return 0;
}
