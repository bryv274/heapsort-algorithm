#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <chrono>

using namespace std;
using namespace std::chrono;

const int arrSize = 100000;
const int heapSize = 100;

//Template For generateArray
// maxValue is the upper bound for the random numbers (1..maxValue)
template <typename T>
void GenerateArray(vector<T>& arr, int n, T maxValue) {
	for (int i = 0; i < n; ++i) {
		T randomNumber = static_cast<T>((rand() % static_cast<long long>(maxValue)) + 1);
		arr.push_back(randomNumber);
	}
}

// Template for max Heap

template <typename T>
class MaxPQHeap {
private:
	// This vector holds the heap
	vector<T> heap;

	// helper index functions
	int parent(int i)      {
		return (i - 1) / 2;    // return index of parent
	}
	int leftChild(int i)   {
		return 2 * i + 1;    // return index of left child
	}
	int rightChild(int i)  {
		return 2 * i + 2;    // return index of right child
	}

	// heap maintenance operations
	void swim(int i) {     // move element at index i up (fix after insert)
		while (i > 0) {
			int parentIndex = parent(i);
			if (heap[parentIndex] < heap[i]) {
				swap(heap[parentIndex], heap[i]);
				i = parentIndex;
			} else {
				break;
			}
		}
	}

	void sink(int i) {
		int n = static_cast<int>(heap.size());
		while (true) {
			int l = leftChild(i);
			int r = rightChild(i);
			int largest = i;

			if (l < n && heap[l] > heap[largest]) {
				largest = l;
			}
			if (r < n && heap[r] > heap[largest]) {
				largest = r;
			}

			if (largest != i) {
				swap(heap[i], heap[largest]);
				i = largest;
			} else {
				break;
			}
		}
	}

public:
	MaxPQHeap() = default;

	bool empty() const {
		return heap.empty();
	}

	int size() const {
		return static_cast<int>(heap.size());
	}

	const T& top() const {      // maximum element
		return heap[0];         // assume not empty when called
	}

	void insert(const T& x) {   // insert new key
		heap.push_back(x);      // put at end
		swim(static_cast<int>(heap.size()) - 1); // fix heap upwards
	}

	void deleteMax() {          // remove maximum (root)
		if (heap.empty()) return;
		heap[0] = heap.back();  // move last element to root
		heap.pop_back();        // shrink
		if (!heap.empty()) {
			sink(0);            // fix heap downwards
		}
	}

	const vector<T>& data() const {
		return heap;
	}
};

// Template to find the  hundred Smallest numbers in the array

template <typename T>
vector<T> hundredSmallest(const vector<T>& arr) {
	MaxPQHeap<T> pq;

	for (const T& x : arr) {
		if (pq.size() < heapSize) {
			// Heap not full yet: just insert
			pq.insert(x);
		} else {
			// Heap full: only keep x if it's smaller than current max
			if (x < pq.top()) {
				pq.deleteMax();
				pq.insert(x);
			}
		}
	}

	// Now the heap contains the 100 smallest elements (in heap order).
	return pq.data();
}



int main() {
	srand(static_cast<unsigned int>(time(0)));

	// int
	vector<int> intArr;
	GenerateArray(intArr, arrSize, 100000);
	{
		auto start = high_resolution_clock::now();
		vector<int> smallest = hundredSmallest(intArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Int Array: " << duration.count() << " ns" << endl;

		for (int x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;

	}

	// long int
	vector<long int> longIntArr;
	GenerateArray(longIntArr, arrSize, 100000L);
	{
		auto start = high_resolution_clock::now();
		vector<long int> smallest = hundredSmallest(longIntArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Long Int Array: " << duration.count() << " ns" << endl;
		for (long int x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;
	}

	// long long int
	vector<long long int> longLongIntArr;
	GenerateArray(longLongIntArr, arrSize, 100000LL);
	{
		auto start = high_resolution_clock::now();
		vector<long long int> smallest = hundredSmallest(longLongIntArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Long Long Int Array: " << duration.count() << " ns" << endl;
		for (long long int x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;
	}

	// float
	vector<float> floatArr;
	GenerateArray(floatArr, arrSize, 100000.0f);
	{
		auto start = high_resolution_clock::now();
		vector<float> smallest = hundredSmallest(floatArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Float Array: " << duration.count() << " ns" << endl;
        
        cout << fixed << setprecision(3);
		for (float x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;
	}

	// double
	vector<double> doubleArr;
	GenerateArray(doubleArr, arrSize, 100000.0);
	{
		auto start = high_resolution_clock::now();
		vector<double> smallest = hundredSmallest(doubleArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Double Array: " << duration.count() << " ns" << endl;
		
		cout << fixed << setprecision(3);
		for (double x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;
	}

	// long double
	vector<long double> longDoubleArr;
	GenerateArray(longDoubleArr, arrSize, 100000.0L);
	{
		auto start = high_resolution_clock::now();
		vector<long double> smallest = hundredSmallest(longDoubleArr);
		auto end = high_resolution_clock::now();

		auto duration = duration_cast<nanoseconds>(end - start);
		cout << "Time taken Long Double Array: " << duration.count() << " ns" << endl;
		
		cout << fixed << setprecision(3);
		
		for (long double x : smallest) {
			cout << x << " ";
		}
		cout << endl << endl << endl << endl;
	}

	return 0;
}
