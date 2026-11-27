#include <iostream>
#include <omp.h>
#include <string>
#include <fstream>
#include <algorithm>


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
        omp_unset_lock(&s);
    }
}

void endWrite(){
    omp_set_lock(&s);
    write = false;
    omp_unset_lock(&s);
}

void writer(int d){
    int n = 100;
    std::string piece = std::to_string(d) + " ";
    std::string text;

    text.reserve(n * piece.size());
    for (int i = 0; i < n; i++) text += piece;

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

    return std::count(text.begin(),text.end(),' ');
}




int main() {
    omp_init_lock(&s);

    writer(0);                   // create the file first

    double start = omp_get_wtime();

    #pragma omp parallel sections 
    {
        #pragma omp section
        {       
            startRead();
            for (int i = 0; i < 100; i++) {
                int result = reader();
                if (result != 100) {
                    std::cout << "torn read: " << result << "\n";
                }

            }
            endRead();
        }

        #pragma omp section
        {
            startWrite();
            for (int i = 100; i < 200; i++) {
                writer(i);
            }
             endWrite();
        }
       
    }

    double end = omp_get_wtime();
    std::cout << "total time: " << end - start << " s\n";

    omp_destroy_lock(&s);
}