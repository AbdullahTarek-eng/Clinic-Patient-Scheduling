#pragma once
template<typename T>
class Node {
private:
	T item;
	Node<T>* next;
public:
	Node(const T& value) {
		item = value;
		next = nullptr;
	}
	void setItem(const T& value) {
		item = value;
	}
	T getItem() const {
		return item;
	}
	void setNext(Node<T>* nextNode) {
		next = nextNode;
	}
	Node<T>* getNext() const {
		return next;
	}
};