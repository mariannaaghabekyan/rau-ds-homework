
#include <iostream>
#include <vector>
#include "MaxHeap.h"

int main() {
    MaxHeap<int> heap;

    heap.push(10);
    heap.push(30);
    heap.push(20);

    std::cout << "Max element: " << heap.top() << std::endl;
    std::cout << "Size: " << heap.size() << std::endl;

    heap.pop();

    std::cout << "After pop: " << heap.top() << std::endl;

    std::vector<int> data = {4, 10, 3, 5, 1};

    MaxHeap<int> heap2(data);

    std::cout << "Heapify top: " << heap2.top() << std::endl;

    std::cout << "Is heap: "
              << MaxHeap<int>::isHeap(data) << std::endl;

    return 0;
}
