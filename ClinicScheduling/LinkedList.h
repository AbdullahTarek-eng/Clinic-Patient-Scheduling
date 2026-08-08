#pragma once
#include <iostream>
#include "Node.h"
template<typename T>
class LinkedList {
private:
	Node<T>* head;
	int count;
public:
	LinkedList() {
		head = nullptr;
		count = 0;
	}
	~LinkedList() {
		clear();
	}
	bool isEmpty() const {
		return head == nullptr;
	}
	int getSize() const {
		return count;
	}
	void addFirst(const T& value) {
		Node<T>* newNode = new Node<T>(value);
		newNode->setNext(head);
		head = newNode;
		count++;
	}
	void addLast(const T& value) {
		Node<T>* newNode = new Node<T>(value);
		if (isEmpty()) {
			head = newNode;
		}
		else {
			Node<T>* temp = head;
			while (temp->getNext() != nullptr) {
				temp = temp->getNext();
			}
			temp->setNext(newNode);
		}
		count++;
	}
	bool removeFirst(T& removedValue) {
		if (isEmpty()) {
			return false;
		}
		Node<T>* nodeToDelete = head;
		removedValue = head->getItem();
		head = head->getNext();
		delete nodeToDelete;
		count--;
		return true;
	}
	bool remove(const T& value) {
		if (isEmpty()) {
			return false;
		}
		if (head->getItem() == value) {
			Node<T>* nodeToDelete = head;
			head = head->getNext();
			delete nodeToDelete;
			count--;
			return true;
		}
		Node<T>* previous = head;
		Node<T>* current = head->getNext();
		while (current != nullptr) {
			if (current->getItem() == value) {
				previous->setNext(current->getNext());
				delete current;
				count--;
				return true;
			}
			previous = current;
			current = current->getNext();
		}
		return false;
	}
	bool contains(const T& value) const {
		Node<T>* temp = head;
		while (temp != nullptr) {
			if (temp->getItem() == value) {
				return true;
			}
			temp = temp->getNext();
		}
		return false;
	}
	bool getEntry(int position, T& value) const {
		if (position < 0 || position >= count) {
			return false;
		}
		Node<T>* temp = head;
		for (int i = 0; i < position; i++) {
			temp = temp->getNext();
		}
		value = temp->getItem();
		return true;
	}
	bool insertAt(int position, const T& value) {
		if (position < 0 || position > count) {
			return false;
		}
		if (position == 0) {
			addFirst(value);
			return true;
		}
		if (position == count) {
			addLast(value);
			return true;
		}
		Node<T>* temp = head;
		for (int i = 0; i < position - 1; i++) {
			temp = temp->getNext();
		}
		Node<T>* newNode = new Node<T>(value);
		newNode->setNext(temp->getNext());
		temp->setNext(newNode);
		count++;
		return true;
	}
	void clear() {
		while (head != nullptr) {
			Node<T>* nodeToDelete = head;
			head = head->getNext();
			delete nodeToDelete;
		}
		count = 0;
	}
	void printAll() const {
		if (head == nullptr) {
			return;
		}
		Node<T> *temp = head;
		while (temp != nullptr) {
			std::cout << temp->getItem() << " ";
			temp = temp->getNext();
		}
	}

};
