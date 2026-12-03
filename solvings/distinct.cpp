#include <iostream>
#include <climits>
int largestNum(int arr[],int size){
    if (size <= 0) return 0;
    int large = arr[0];
    
    for(int i = 1; i < size; i++){
        if(arr[i] > large){
            large = arr[i];
        }
    }
   
    return large;
}
int secondLarge(int arr[],int size){
    if (size <= 0) return 0;
    int second = INT_MIN;
    int largest = largestNum(arr,size);
    for(int i = 0; i < size; i++){
        if(arr[i] > second && arr[i] < largest){
            second = arr[i];
        }
    }
   
    return second;
}
int thirdlargest(int arr[],int size){
    if (size <= 0) return 0;
    int second = secondLarge(arr,size);
    int third = INT_MIN;
    for(int i = 0; i < size; i++){
        if(arr[i] > third && arr[i] < second) third = arr[i];
    }
    
    return third;
}

int main(){
    int arr[] = {-8,-2,-4,-7,-1,-2,-1};
    int size = sizeof(arr)/sizeof(arr[0]);

    int largest = largestNum(arr,size);
    int second = secondLarge(arr,size);
    int third = thirdlargest(arr,size);
    std::cout << "The largest is " << largest << " and the second largest is "  << second << " and the third largest is " << third << std::endl;

    return 0;
}