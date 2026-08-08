#pragma once
#include <iostream>
#include "LinkedList.h"

template<typename T>
class LinkedQueue {
private:
    LinkedList<T> list;

public:
    LinkedQueue() {}

    ~LinkedQueue() {
        clear();
    }

    bool isEmpty()const {
        return list.isEmpty();
    }

    int getSize()const {
        return list.getSize();
    }

    void enqueue(const T& value) {
        list.addLast(value);
    }

    bool dequeue(T& removedValue) {
        return list.removeFirst(removedValue);
    }

    bool peek(T& frontValue)const {
        return list.getEntry(0, frontValue);
    }

    bool getEntry(int index, T& value)const {
        return list.getEntry(index, value);
    }

    void clear() {
        list.clear();
    }

    void printAll()const {
        for (int i = 0; i < list.getSize(); i++) {
            T item;
            list.getEntry(i, item);

            std::cout << item->getID();

            if (i != list.getSize() - 1) {
                std::cout << " ";
            }
        }
    }
};