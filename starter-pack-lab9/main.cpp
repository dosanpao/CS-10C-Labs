#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
using std::cout;
using std::endl;

using namespace std;

using std::clock_t;
const int CLOCKS_PER_MS = CLOCKS_PER_SEC/1000; //clock per milliseconds

#include <chrono>
using std::chrono::steady_clock;
using std::chrono::microseconds;
using std::chrono::time_point;
using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;

const int NUMBERS_SIZE = 50000;

// Provided by zybooks
int genRandInt(int low, int high) {
   return low + rand() % (high - low + 1);
}

// Provided by zybooks
void fillArrays(int arr1[], int arr2[],int arr3[]) {
  for(int i = 0; i < NUMBERS_SIZE; ++i){
    arr1[i] = genRandInt(0,NUMBERS_SIZE);
    arr2[i] = arr1[i];
    arr3[i] = arr1[i];
  }
}

int QPartition(int numbers[], int low, int high) { // Paritions the array give a low and high index and returns the new low index
  int midpoint = low + (high - low) / 2; // finding midpoint
  int pivot = numbers[midpoint];

  bool done = false;
  while (!done) {  // iterates until it finds the low and high indecies
    while (numbers[low] < pivot) {
      low += 1;
    }
    while (pivot < numbers[high]) {
      high -= 1;
    }
    if (low >= high) { 
      done = true; // end while loop
    }
    else {
      // Swapping numbers[low] and numbers[high]
      int swapVal = numbers[low];
      numbers[low] = numbers[high];
      numbers[high] = swapVal;
      // Updating low and high
      low += 1;
      high -= 1;
    }
  }
  return high;
}

void Quicksort_midpoint(int numbers[], int i, int k) { // Recursively quick sorts given array given the starting low and high indecies
  if (i >= k) {
    return;
  }

  int lowIndex = QPartition(numbers, i, k);
  Quicksort_midpoint(numbers, i, lowIndex);
  Quicksort_midpoint(numbers, lowIndex + 1, k);
}

void Quicksort_medianOfThree(int numbers[], int i, int k) { // Also recusively sorts given arraay and given the starting low and high indecies
  if (i >= k) {
    return;
  }

  int lowIndex = QPartition(numbers, i, k);
  Quicksort_medianOfThree(numbers, i, lowIndex);
  Quicksort_medianOfThree(numbers, lowIndex + 1, k);
}

void InsertionSort(int numbers[], int numbersSize) { // Sorts given array using insertion sort
  for (int i = 1; i < numbersSize; i++) {
    int j = i;
    
    while (j > 0 && numbers[j] < numbers[j - 1]) { //repeatedly swaps numbers[j] with numbers[j - 1]
      int swapVal = numbers[j];
      numbers[j] = numbers[j - 1];
      numbers[j-1] = swapVal;
      j--; // decrement j
    }
  }
}

// A helper function that will let us know if we have sorted
// everything
static bool is_sorted(int numbers[], int numbersSize) {
  if (numbersSize <= 0) return true;
  int last = numbers[0];
  for(int i=0; i < numbersSize; ++i) {
    int curr = numbers[i];
    if (curr < last) return false;
    last = curr;
  }
  return true;
}

static void copy_vector_into_array(const std::vector<int>& source, int array[]) {
  for(int i=0;i<static_cast<int>(source.size()); ++i) {
    array[i] = source[i];
  }
}


int main() {
  std::vector<int> sample;
  sample.reserve(NUMBERS_SIZE);
  for(int i=0; i<NUMBERS_SIZE; ++i) {
    sample.push_back(rand() % (NUMBERS_SIZE + 1));
  }
  
  int test_sizes[4] = { 10, 100, 1000, 50000 };
  int test_array[NUMBERS_SIZE];
  for(int i=0; i<4; ++i) {
    int size = test_sizes[i];
    cout << endl;
    cout << "-------------------- size " << size << " --------------------" << endl;

    // Quicksort midpoint
    {
      copy_vector_into_array(sample, test_array);
      time_point<steady_clock> start = steady_clock::now();
      Quicksort_midpoint(test_array, test_array[0], test_array[size - 1]);

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for quicksort midpoint " << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }
    
    // Quicksort median of three
    {
      copy_vector_into_array(sample, test_array);
      time_point<steady_clock> start = steady_clock::now();
      Quicksort_medianOfThree(test_array, test_array[0], test_array[size - 1]);

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for quicksort median of three" << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }
    //Insertion sort
    {
      copy_vector_into_array(sample, test_array);
      time_point<steady_clock> start = steady_clock::now();
      InsertionSort(test_array, size);

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for insertion sort " << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }
    
  }
 
  return 0;
}
