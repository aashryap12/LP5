#include<iostream>
#include<omp.h>
#include<bits/stdc++.h>
#include<iomanip>

using namespace std;

void sequential_bubble_sort(int arr[], int size) {

    int array[size];

    for(int i = 0; i < size; i++)
        array[i] = arr[i];

    double start = omp_get_wtime();

    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1])
                swap(array[j], array[j + 1]);
        }
    }

    double end = omp_get_wtime();

    cout << "\nSequential Bubble Sort:\n";

    for(int i = 0; i < size; i++)
        cout << array[i] << " ";

    cout << fixed << setprecision(6);

    cout << "\nTime Required: "
         << (end - start) * 1000
         << " ms\n";
}

void parallel_bubble_sort(int arr[], int size) {

    int array[size];

    for(int i = 0; i < size; i++)
        array[i] = arr[i];

    double start = omp_get_wtime();

    for(int k = 0; k < size; k++) {

        if(k % 2 == 0) {

            #pragma omp parallel for
            for(int i = 1; i < size - 1; i += 2) {
                if(array[i] > array[i + 1])
                    swap(array[i], array[i + 1]);
            }

        } else {

            #pragma omp parallel for
            for(int i = 0; i < size - 1; i += 2) {
                if(array[i] > array[i + 1])
                    swap(array[i], array[i + 1]);
            }
        }
    }

    double end = omp_get_wtime();

    cout << "\nParallel Bubble Sort:\n";

    for(int i = 0; i < size; i++)
        cout << array[i] << " ";

    cout << fixed << setprecision(6);

    cout << "\nTime Required: "
         << (end - start) * 1000
         << " ms\n";
}

void merge(int array[], int low, int mid, int high, int size) {

    int temp[size];

    int i = low;
    int j = mid + 1;
    int k = 0;

    while(i <= mid && j <= high) {

        if(array[i] < array[j])
            temp[k++] = array[i++];
        else
            temp[k++] = array[j++];
    }

    while(i <= mid)
        temp[k++] = array[i++];

    while(j <= high)
        temp[k++] = array[j++];

    k = 0;

    for(int i = low; i <= high; i++)
        array[i] = temp[k++];
}

void mergesort(int array[], int low, int high, int size) {

    if(low < high) {

        int mid = (low + high) / 2;

        mergesort(array, low, mid, size);
        mergesort(array, mid + 1, high, size);

        merge(array, low, mid, high, size);
    }
}

void perform_merge_sort(int arr[], int size) {

    int array[size];

    for(int i = 0; i < size; i++)
        array[i] = arr[i];

    double start = omp_get_wtime();

    mergesort(array, 0, size - 1, size);

    double end = omp_get_wtime();

    cout << "\nSequential Merge Sort:\n";

    for(int i = 0; i < size; i++)
        cout << array[i] << " ";

    cout << fixed << setprecision(6);

    cout << "\nTime Required: "
         << (end - start) * 1000
         << " ms\n";
}

void p_mergesort(int array[], int low, int high, int size) {

    if(low < high) {

        int mid = (low + high) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            p_mergesort(array, low, mid, size);

            #pragma omp section
            p_mergesort(array, mid + 1, high, size);
        }

        merge(array, low, mid, high, size);
    }
}

void perform_p_merge_sort(int arr[], int size) {

    int array[size];

    for(int i = 0; i < size; i++)
        array[i] = arr[i];

    double start = omp_get_wtime();

    p_mergesort(array, 0, size - 1, size);

    double end = omp_get_wtime();

    cout << "\nParallel Merge Sort:\n";

    for(int i = 0; i < size; i++)
        cout << array[i] << " ";

    cout << fixed << setprecision(6);

    cout << "\nTime Required: "
         << (end - start) * 1000
         << " ms\n";
}

int main() {

    int SIZE;

    cout << "Enter size of array: ";
    cin >> SIZE;

    int array[SIZE];

    cout << "Enter array elements:\n";

    for(int i = 0; i < SIZE; i++)
        cin >> array[i];

    sequential_bubble_sort(array, SIZE);

    parallel_bubble_sort(array, SIZE);

    perform_merge_sort(array, SIZE);

    perform_p_merge_sort(array, SIZE);

    return 0;
}