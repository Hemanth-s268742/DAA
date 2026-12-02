
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>

using namespace std;
using namespace chrono;

// -------- MAX HEAPIFY --------
void maxHeapify(vector<int> &arr, int size, int i)
{
    // Assume current node is the largest
    int largest = i;

    // Find left and right child positions
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // Check if left child is greater than current largest
    if (left < size && arr[left] > arr[largest])
        largest = left;

    // Check if right child is greater than current largest
    if (right < size && arr[right] > arr[largest])
        largest = right;

    // If largest is not the current node, swap elements
    if (largest != i)
    {
        swap(arr[i], arr[largest]);

        // Apply heapify again to maintain Max Heap property
        maxHeapify(arr, size, largest);
    }
}

// -------- MAX HEAP SORT --------
void maxHeapSort(vector<int> &arr)
{
    int n = arr.size();

    // Build the Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);

    // Extract the largest element one by one
    for (int i = n - 1; i > 0; i--)
    {
        // Move largest element to the end
        swap(arr[0], arr[i]);

        // Restore Max Heap property
        maxHeapify(arr, i, 0);
    }
}

// -------- MIN HEAPIFY --------
void minHeapify(vector<int> &arr, int size, int i)
{
    // Assume current node is the smallest
    int smallest = i;

    // Find left and right child positions
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // Check if left child is smaller than current smallest
    if (left < size && arr[left] < arr[smallest])
        smallest = left;

    // Check if right child is smaller than current smallest
    if (right < size && arr[right] < arr[smallest])
        smallest = right;

    // If smallest is not the current node, swap elements
    if (smallest != i)
    {
        swap(arr[i], arr[smallest]);

        // Apply heapify again to maintain Min Heap property
        minHeapify(arr, size, smallest);
    }
}

// -------- MIN HEAP SORT --------
void minHeapSort(vector<int> &arr)
{
    int n = arr.size();

    // Build the Min Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        minHeapify(arr, n, i);

    // Extract the smallest element one by one
    for (int i = n - 1; i > 0; i--)
    {
        // Move smallest element to the end
        swap(arr[0], arr[i]);

        // Restore Min Heap property
        minHeapify(arr, i, 0);
    }

    // Reverse array to get ascending order
    reverse(arr.begin(), arr.end());
}

// -------- MAIN FUNCTION --------
int main()
{
    int n;

    // Get the number of elements
    cout << "Enter number of elements: ";
    cin >> n;

    // Create an array of given size
    vector<int> arr(n);

    // Generate random numbers
    srand(time(0));

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;

    // Create separate copies for both sorting methods
    vector<int> maxArr = arr;
    vector<int> minArr = arr;

    // -------- MAX HEAP TIME --------

    // Record starting time
    auto startMax = high_resolution_clock::now();

    // Perform Max Heap Sort
    maxHeapSort(maxArr);

    // Record ending time
    auto endMax = high_resolution_clock::now();

    // -------- MIN HEAP TIME --------

    // Record starting time
    auto startMin = high_resolution_clock::now();

    // Perform Min Heap Sort
    minHeapSort(minArr);

    // Record ending time
    auto endMin = high_resolution_clock::now();

    // -------- TIME CALCULATION --------

    // Calculate Max Heap execution time
    auto nanoMax = duration_cast<nanoseconds>(endMax - startMax);
    auto microMax = duration_cast<microseconds>(endMax - startMax);

    // Calculate Min Heap execution time
    auto nanoMin = duration_cast<nanoseconds>(endMin - startMin);
    auto microMin = duration_cast<microseconds>(endMin - startMin);

    // -------- OUTPUT --------

    // Display Max Heap Sort execution time
    cout << "\n========== MAX HEAP SORT ==========\n";
    cout << "Nanoseconds  : " << nanoMax.count() << " ns\n";
    cout << "Microseconds : " << microMax.count() << " us\n";

    // Display Min Heap Sort execution time
    cout << "\n========== MIN HEAP SORT ==========\n";
    cout << "Nanoseconds  : " << nanoMin.count() << " ns\n";
    cout << "Microseconds : " << microMin.count() << " us\n";

    // End the program
    return 0;
}
