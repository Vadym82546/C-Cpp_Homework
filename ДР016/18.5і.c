#include <initializer_list>
#include <iostream>
#include <utility>
#include <vector>

template <typename T>
class Array {
private:
    int size = 0;
    std::vector<T> data;

    static void heapify(T* arr, int n, int i) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }
        if (largest != i) {
            std::swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }

public:
    Array(int n) : size(n), data(n) {}

    Array(std::initializer_list<T> list)
        : size(static_cast<int>(list.size())), data(list) {}

    static void heap_sort(T* arr, int n) {
        for (int i = n / 2 - 1; i >= 0; --i) {
            heapify(arr, n, i);
        }
        for (int i = n - 1; i > 0; --i) {
            std::swap(arr[0], arr[i]);
            heapify(arr, i, 0);
        }
    }

    static void heap_sort(Array<T>& arr) {
        heap_sort(arr.data.data(), arr.size);
    }

    void heap_sort() {
        heap_sort(data.data(), size);
    }

    void print() const {
        for (int i = 0; i < size; ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << "\n";
    }
};

int main() {
    Array<int> arr1 = {12, 11, 13, 5, 6, 7};
    std::cout << "Початковий масив 1: ";
    arr1.print();

    arr1.heap_sort();
    std::cout << "Після методу сортування: ";
    arr1.print();

    Array<double> arr2 = {4.5, -1.2, 8.0, 0.3, 2.7};
    std::cout << "\nПочатковий масив 2: ";
    arr2.print();

    Array<double>::heap_sort(arr2);
    std::cout << "Після статичного сортування: ";
    arr2.print();

    return 0;
}