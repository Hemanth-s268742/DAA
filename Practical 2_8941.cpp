
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

// Linear Search Function
int linearSearch(const vector<int>& arr, int key)
{
    // Check each element one by one
    for (int i = 0; i < arr.size(); i++)
    {
        // Check if the element matches the key
        if (arr[i] == key)
            return i;
    }

    // Return -1 if element is not found
    return -1;
}

// Binary Search Function
int binarySearch(const vector<int>& arr, int key)
{
    // Initialize left and right positions
    int left = 0, right = arr.size() - 1;

    // Repeat until search range becomes empty
    while (left <= right)
    {
        // Find the middle position
        int mid = left + (right - left) / 2;

        // Check if middle element matches the key
        if (arr[mid] == key)
            return mid;

        // Search in the right half
        else if (arr[mid] < key)
            left = mid + 1;

        // Search in the left half
        else
            right = mid - 1;
    }

    // Return -1 if element is not found
    return -1;
}

// Main Function
int main()
{
    // Create an array containing 200000 elements
    int n = 200000;
    vector<int> arr(n);

    // Fill the array with sorted values
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;

    // Get the element to search
    int key;
    cout << "Enter element to search: ";
    cin >> key;

    int result;

    // -------- Linear Search Timing --------

    // Record starting time
    auto start1 = high_resolution_clock::now();

    // Perform Linear Search
    result = linearSearch(arr, key);

    // Record ending time
    auto end1 = high_resolution_clock::now();

    // Calculate execution time in microseconds
    auto time1 = duration_cast<microseconds>(end1 - start1);

    // Display Linear Search result
    cout << "\nLinear Search:\n";

    if (result != -1)
        cout << "Found at index: " << result << endl;
    else
        cout << "Not found\n";

    // Display Linear Search execution time
    cout << "Time Taken: " << time1.count()
         << " microseconds\n";


    // -------- Binary Search Timing --------

    // Record starting time
    auto start2 = high_resolution_clock::now();

    // Perform Binary Search
    result = binarySearch(arr, key);

    // Record ending time
    auto end2 = high_resolution_clock::now();

    // Calculate execution time in microseconds
    auto time2 = duration_cast<microseconds>(end2 - start2);

    // Display Binary Search result
    cout << "\nBinary Search:\n";

    if (result != -1)
        cout << "Found at index: " << result << endl;
    else
        cout << "Not found\n";

    // Display Binary Search execution time
    cout << "Time Taken: " << time2.count()
         << " microseconds\n";

    // End the program
    return 0;
}
