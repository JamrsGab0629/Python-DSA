#include <iostream>

void denomination(int amount ,const int arr[],size_t size){
    if(amount <= 0) return;

    for(int i = 0; i < size; i++){
        int count = amount / arr[i];
        amount %= arr[i];
        if(count > 0) std::cout << arr[i] << " x " << count << std::endl;
    }

}

int main(){
    int arr[] = {1000,500,200,100,50,20,10,1};
    size_t size = sizeof(arr)/sizeof(arr[0]);
    int amount = 0;
    std::cout << "Enter the amount ";
    std::cin >> amount;
    denomination(amount,arr,size);

    return 0;
}