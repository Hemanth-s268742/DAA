
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Bubble Sort
void bubble(vector<int> &a)
{
    int size = a.size();

    // Repeat passes until the array is sorted
    for(int i = 0; i < size - 1; i++)
    {
        bool swapped = false;

        // Compare adjacent elements
        for(int j = 0; j < size - i - 1; j++)
        {
            // Swap if elements are in the wrong order
            if(a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }

        // Stop if no swapping takes place
        if(!swapped)
            break;
    }
}

// Selection Sort
void selectSort(vector<int> &a)
{
    int size = a.size();

    // Find the smallest element in each pass
    for(int i = 0; i < size - 1; i++)
    {
        int smallest = i;

        // Search for the minimum element
        for(int j = i + 1; j < size; j++)
        {
            if(a[j] < a[smallest])
                smallest = j;
        }

        // Place the smallest element at the correct position
        if(smallest != i)
            swap(a[i], a[smallest]);
    }
}

// Insertion Sort
void insertSort(vector<int> &a)
{
    int size = a.size();

    // Start from the second element
    for(int i = 1; i < size; i++)
    {
        int current = a[i];
        int j = i - 1;

        // Shift larger elements one position to the right
        while(j >= 0 && a[j] > current)
        {
            a[j + 1] = a[j];
            j--;
        }

        // Insert the current element at the correct position
        a[j + 1] = current;
    }
}

// Merge Sort - Merge two sorted parts
void mergeArray(vector<int> &a, int left, int mid, int right)
{
    vector<int> temp;

    int i = left;
    int j = mid + 1;

    // Compare elements from both halves
    while(i <= mid && j <= right)
    {
        if(a[i] <= a[j])
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }

    // Copy remaining elements from left half
    while(i <= mid)
        temp.push_back(a[i++]);

    // Copy remaining elements from right half
    while(j <= right)
        temp.push_back(a[j++]);

    // Copy merged elements back to original array
    for(int k = 0; k < temp.size(); k++)
        a[left + k] = temp[k];
}

// Merge Sort - Divide the array into smaller parts
void mergeDivide(vector<int> &a, int left, int right)
{
    // Base condition: stop when only one element remains
    if(left >= right)
        return;

    // Find the middle position
    int mid = left + (right - left) / 2;

    // Divide the array into two halves
    mergeDivide(a, left, mid);
    mergeDivide(a, mid + 1, right);

    // Merge the two sorted halves
    mergeArray(a, left, mid, right);
}

// Quick Sort - Partition the array
int partitionArray(vector<int> &a, int low, int high)
{
    // Select the first element as pivot
    int pivot = a[low];
    int i = low + 1;
    int j = high;

    while(true)
    {
        // Find an element greater than the pivot
        while(i <= high && a[i] <= pivot)
            i++;

        // Find an element smaller than or equal to the pivot
        while(a[j] > pivot)
            j--;

        // Stop when both pointers cross
        if(i >= j)
            break;

        // Swap the misplaced elements
        swap(a[i], a[j]);
    }

    // Place pivot in its correct position
    swap(a[low], a[j]);

    return j;
}

// Quick Sort - Recursively sort both parts
void quickArrange(vector<int> &a, int low, int high)
{
    if(low < high)
    {
        // Find the pivot position
        int p = partitionArray(a, low, high);

        // Sort the left and right subarrays
        quickArrange(a, low, p - 1);
        quickArrange(a, p + 1, high);
    }
}

// Main Function
int main()
{
    // Define the total number of elements
    const int SIZE = 100;

    vector<int> numbers(SIZE);
    vector<int> sample;

    // Generate random numbers
    srand((unsigned)time(NULL));

    for(int i = 0; i < SIZE; i++)
        numbers[i] = rand() % 1000;

    cout << "Total Elements : " << SIZE << "\n\n";

    // Measure Bubble Sort execution time
    auto start = high_resolution_clock::now();
    sample = numbers;
    bubble(sample);
    auto end = high_resolution_clock::now();

    cout << "Bubble Sort Time    : "
         << duration_cast<microseconds>(end - start).count()
         << " microseconds\n";

    // Measure Selection Sort execution time
    start = high_resolution_clock::now();
    sample = numbers;
    selectSort(sample);
    end = high_resolution_clock::now();

    cout << "Selection Sort Time : "
         << duration_cast<microseconds>(end - start).count()
         << " microseconds\n";

    // Measure Insertion Sort execution time
    start = high_resolution_clock::now();
    sample = numbers;
    insertSort(sample);
    end = high_resolution_clock::now();

    cout << "Insertion Sort Time : "
         << duration_cast<microseconds>(end - start).count()
         << " microseconds\n";

    // Measure Merge Sort execution time
    start = high_resolution_clock::now();
    sample = numbers;
    mergeDivide(sample, 0, SIZE - 1);
    end = high_resolution_clock::now();

    cout << "Merge Sort Time     : "
         << duration_cast<microseconds>(end - start).count()
         << " microseconds\n";

    // Measure Quick Sort execution time
    start = high_resolution_clock::now();
    sample = numbers;
    quickArrange(sample, 0, SIZE - 1);
    end = high_resolution_clock::now();

    cout << "Quick Sort Time     : "
         << duration_cast<microseconds>(end - start).count()
         << " microseconds\n";

    // End the program----
    return 0;
}
