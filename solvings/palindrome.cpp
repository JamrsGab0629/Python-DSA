#include <iostream>
#include <cctype>

bool is_palindrome(std::string text){
    int size = text.size();
    int left = 0;
    int right = size - 1;
    while(left < right){
       while(left < right && text[left] == ' ') left++;
       while(left < right && text[right] == ' ') right--;

            if(std::tolower(text[left]) != std::tolower(text[right])){
                return false;
            }
        
        left++;
        right--;
    }
         return true;
    }
    
    
int main(){
    std::string text = "RACE CAR";

    std::cout << std::boolalpha << is_palindrome(text) << std::endl;

    return 0;
}