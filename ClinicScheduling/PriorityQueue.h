#pragma once
#include "LinkedList.h"
template <typename T>
class PriorityQueue {
private:
	LinkedList<Patient*> list;
public:
	bool isEmpty() const {
		return list.isEmpty();
	}
	int getSize() {
		return list.getSize();
	}
	void enqueue(Patient* patient) {
		int position = 0;
		Patient* currentPatient = nullptr;
		while (position < list.getSize()) {
			list.getEntry(position, currentPatient);
			if (patient->getSeverity() > currentPatient->getSeverity()) {
				break;
			}
			position++;
		}
		list.insertAt(position, patient);
	}
	bool dequeue(Patient*& frontPatient) const {
		return list.getEntry(0, frontPatient);
	}
	void clear() {
		list.clear();
	}
};