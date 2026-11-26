#include <iostream>
#include <omp.h>
#include <string>
#include <fstream>
#include <algorithm>


omp_lock_t s;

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


// writer() and reader() go here, exactly as before

int main() {
    omp_init_lock(&s);

    writer(0);                   // create the file first

    double start = omp_get_wtime();

    #pragma omp parallel sections 
    {
        #pragma omp section
        {
            for (int i = 0; i < 100; i++) {
                int result = reader();
                if (result != 100) {
                    std::cout << "torn read: " << result << "\n";
                }
            }
        }

        #pragma omp section
        {
            for (int i = 100; i < 200; i++) {
                writer(i);
            }
        }
    }

    double end = omp_get_wtime();
    std::cout << "total time: " << end - start << " s\n";

    omp_destroy_lock(&s);
}