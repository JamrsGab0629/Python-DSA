#include <iostream>

void reverseARR(int arr[],int size){
    if(size <= 0) return;
    int left = 0;
    int right = size - 1;
    int temp = 0;
    while (left < right)
    {   
        temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;

        left++;
        right--;

    }
    
}

int main(){

    int arr[] = {1,2,3,4,5};
    int size = sizeof(arr)/sizeof(arr[0]);

    reverseARR(arr,size);
    for(int i = 0; i < size; i++){
        std::cout << arr[i];
    }
    


    return 0;
}