#pragma once
#include "LinkedList.h"
template<typename T>
class LinkedQueue {
private:
	LinkedList<T> list;
public:
	LinkedQueue() {}
	~LinkedQueue() { clear(); }
	bool isEmpty() const {
		return list.isEmpty();
	}
	int getSize() const {
		return list.getSize();
	}
	void enqueue(const T& value) {
		list.addLast(value);
	}
	bool dequeue(T& removedValue) {
		return list.removeFirst(removedValue);
	}
	bool peek(T& frontValue) const {
		return list.getEntry(0, frontValue);
	}
	void clear() {
		list.clear();
	}
	void printAll() {
		list.printAll();
	}
};