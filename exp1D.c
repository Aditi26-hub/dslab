#include <stdio.h> 
// Function to swap two elements 
void swap(int* a, int* b) { 
int temp = *a; 
*a = *b; 
*b = temp; 
} 
// Partition functionint partition(int arr[], int low, int high) { 
    int pivot = arr[high];  // pivot 
    int i = (low - 1);      // index of smaller element 
 
    for (int j = low; j < high; j++) { 
        // If current element is smaller than or equal to pivot 
        if (arr[j] <= pivot) { 
            i++;            // increment index of smaller element 
            swap(&arr[i], &arr[j]); 
        } 
    } 
    swap(&arr[i + 1], &arr[high]); 
    return (i + 1); 
} 
 
// QuickSort function 
void quickSort(int arr[], int low, int high) { 
    if (low < high) { 
        // pi is partitioning index 
        int pi = partition(arr, low, high); 
 
        // Separately sort elements before and after partition 
        quickSort(arr, low, pi - 1); 
        quickSort(arr, pi + 1, high); 
    } 
} 
 
// Function to print the array 
void printArray(int arr[], int size) { 
    for (int i = 0; i < size; i++) 
        printf("%d ", arr[i]); 
    printf("\n"); 
} 
 
// Main function 
int main() { 
    int arr[] = {10, 7, 8, 9, 1, 5}; 
    int n = sizeof(arr) / sizeof(arr[0]); 
 
    printf("Original array:\n"); 
    printArray(arr, n); 
 
    quickSort(arr, 0, n - 1); 
 
    printf("Sorted array:\n");printArray(arr, n); 
return 0; 
} 