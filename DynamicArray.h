#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include "Edge.h"

class DynamicArray {
private:
    Edge* data;
    int capacity;
    int size;
    
    void resize(int newCapacity) {
        Edge* newData = new Edge[newCapacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    void bubbleSort() {
        if (size <= 1) return;
        
        for (int i = 0; i < size - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < size - i - 1; j++) {
                if (data[j + 1] < data[j]) {
                    Edge temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }
    
public:
    DynamicArray() : data(new Edge[10]), capacity(10), size(0) {}
    
    ~DynamicArray() {
        delete[] data;
    }
    
    void push_back(const Edge& edge) {
        if (size >= capacity) {
            resize(capacity * 2);
        }
        data[size++] = edge;
    }
    
    Edge& operator[](int index) {
        return data[index];
    }
    
    const Edge& operator[](int index) const {
        return data[index];
    }
    
    int getSize() const { 
        return size; 
    }
    
    bool isEmpty() const { 
        return size == 0; 
    }
    
    void sort() {
        bubbleSort();
    }
};

#endif