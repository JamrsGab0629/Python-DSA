#include <fstream>
#include <omp.h>
#include <iostream>
#include <string>
#include <sstream>


omp_lock_t s;

void writer(int d) {
    std::string piece = std::to_string(d) + " ";
    std::string text;
    text.reserve(200000 * piece.size());
    for (int i = 0; i < 200000; i++) text += piece;   // built outside the lock

    omp_set_lock(&s);
    std::ofstream out("sample.txt");
    out << text;
    out.close();
    omp_unset_lock(&s);
}



int reader() {
    std::string text;

    omp_set_lock(&s);
    {
        std::ifstream in("sample.txt");
        std::ostringstream ss;
        ss << in.rdbuf();            // read the whole file at once
        text = ss.str();
    }                                // file closed here
    omp_unset_lock(&s);

    int count = 0;                   // count the numbers outside the lock
    bool inNumber = false;
    for (char c : text) {
        if (c != ' ' && !inNumber) { count++; inNumber = true; }
        else if (c == ' ') inNumber = false;
    }
    return count;
}


int main(){
    writer(0);
    omp_init_lock(&s);


    #pragma omp parallel sections
    {
        
        #pragma omp section
        {   
            double t1 = omp_get_wtime();
            for (int i = 0; i < 100; i++){
                int result = reader();
                if(result != 200000) {std::cout << "The result was not 200,000" << result << "\n";
                }
                
                // }else{
                //     std::cout << "Right result" << result << "\n";
                // }
            }

            double t2 = omp_get_wtime();
            std::cout << "the time on reader is " << t2 - t1 << "\n";
            
        }
        #pragma omp section
        {
        double t3 = omp_get_wtime();
          for(int i = 0; i < 200; i++){
                writer(i);
          }
            std::cout << "the time on writer is " << omp_get_wtime() - t3 << "\n";
        }
      
    }

    omp_destroy_lock(&s);
    return 0;
}


