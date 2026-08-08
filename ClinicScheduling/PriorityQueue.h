#pragma once
#include <iostream>
#include "LinkedList.h"

template<typename T>
class PriorityItem {
private:
    T value;
    int priority;

public:
    PriorityItem() {
        value = T();
        priority = 0;
    }

    PriorityItem(const T& newValue, int newPriority) {
        value = newValue;
        priority = newPriority;
    }

    T getValue()const {
        return value;
    }

    int getPriority()const {
        return priority;
    }
};

template<typename T>
class PriorityQueue {
private:
    LinkedList<PriorityItem<T>> list;

public:
    bool isEmpty()const {
        return list.isEmpty();
    }

    int getSize()const {
        return list.getSize();
    }

    void enqueue(const T& value, int priority) {
        PriorityItem<T> newItem(value, priority);
        PriorityItem<T> currentItem;
        int position = 0;

        while (position < list.getSize()) {
            list.getEntry(position, currentItem);

            if (priority > currentItem.getPriority()) {
                break;
            }

            position++;
        }

        list.insertAt(position, newItem);
    }

    bool dequeue(T& removedValue) {
        PriorityItem<T> removedItem;

        if (!list.removeFirst(removedItem)) {
            return false;
        }

        removedValue = removedItem.getValue();
        return true;
    }

    bool peek(T& frontValue)const {
        PriorityItem<T> frontItem;

        if (!list.getEntry(0, frontItem)) {
            return false;
        }

        frontValue = frontItem.getValue();
        return true;
    }

    bool peekPriority(int& frontPriority)const {
        PriorityItem<T> frontItem;

        if (!list.getEntry(0, frontItem)) {
            return false;
        }

        frontPriority = frontItem.getPriority();
        return true;
    }

    bool getEntry(int index, T& value)const {
        PriorityItem<T> item;

        if (!list.getEntry(index, item)) {
            return false;
        }

        value = item.getValue();
        return true;
    }

    void clear() {
        list.clear();
    }

    void printAll()const {
        for (int i = 0; i < list.getSize(); i++) {
            PriorityItem<T> item;
            list.getEntry(i, item);

            std::cout << item.getValue()->getID();

            if (i != list.getSize() - 1) {
                std::cout << " ";
            }
        }
    }
};