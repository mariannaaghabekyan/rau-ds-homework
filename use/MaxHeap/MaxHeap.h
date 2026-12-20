
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include <stdexcept>
#include <cstddef>
#include <algorithm>


template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;

    size_t parent(size_t i) const {
        if (i == 0) {
            throw std::out_of_range("Root has no parent");
        }

        return (i - 1) / 2;
    }

    size_t leftChild(size_t i) const {
        return 2 * i + 1;
    }

    size_t rightChild(size_t i) const {
        return 2 * i + 2;
    }
    
    void siftUp(size_t i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            std::swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }
    
    void siftDown(size_t i) {
        size_t n = heap.size();

        while (true) {
            size_t largest = i;
            size_t left = leftChild(i);
            size_t right = rightChild(i);

            if (left < n && heap[largest] < heap[left]) {
                largest = left;
            }

            if (right < n && heap[largest] < heap[right]) {
                largest = right;
            }

            if (largest == i) {
                break;
            }

            std::swap(heap[i], heap[largest]);
            i = largest;
        }
    }

public:
MaxHeap(){}
 void push(const T& value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

void pop() {
        if (heap.empty()) {
            throw std::out_of_range("Heap is empty");
        }

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            siftDown(0);
        }
    }
    const T& top() const {
        if (heap.empty()) {
            throw std::out_of_range("Heap is empty");
        }

        return heap[0];
    }
    size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    void clear() {
        heap.clear();
    }

    static bool isHeap(const std::vector<T>& data) {
        size_t n = data.size();

        for (size_t i = 0; i < n / 2; i++) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;

            if (left < n && data[i] < data[left]) {
                return false;
            }

            if (right < n && data[i] < data[right]) {
                return false;
            }
        }

        return true;
    }


    MaxHeap(const std::vector<T>& data) {
        heap = data;

        if (heap.empty()) {
            return;
        }

        for (int i = static_cast<int>(heap.size() / 2) - 1;
             i >= 0; --i) {
            siftDown(static_cast<size_t>(i));
        }
    }
};

#endif
