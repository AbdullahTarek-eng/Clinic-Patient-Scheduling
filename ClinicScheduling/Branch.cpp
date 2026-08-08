#include "Branch.h"
#include <iostream>

using namespace std;

Branch::Branch(int n) {
	number = n;
}

Branch::~Branch() {
	Doctor* doctor = nullptr;

	while (doctors.removeFirst(doctor)) {
		delete doctor;
	}
}

void Branch::Add_Doctor(Doctor* d) {
	if (d != nullptr) {
		doctors.addLast(d);
	}
}

void Branch::Add_EmergencyWaiting(Patient* p) {
	if (p == nullptr) {
		return;
	}

	LinkedQueue<Patient*> tempQueue;
	Patient* current = nullptr;
	bool inserted = false;

	while (!emergencyWaiting.isEmpty()) {
		emergencyWaiting.dequeue(current);

		if (!inserted && p->getCheckInTime() < current->getCheckInTime()) {
			tempQueue.enqueue(p);
			inserted = true;
		}

		tempQueue.enqueue(current);
	}

	if (!inserted) {
		tempQueue.enqueue(p);
	}

	while (!tempQueue.isEmpty()) {
		tempQueue.dequeue(current);
		emergencyWaiting.enqueue(current);
	}
}

void Branch::Add_RegularWaiting(Patient* p, int priority) {
	if (p != nullptr) {
		regularWaiting.enqueue(p, priority);
	}
}

int Branch::get_Branchnumber()const {
	return number;
}

int Branch::get_NumDoctors()const {
	return doctors.getSize();
}

int Branch::get_NumEmergencyWaiting()const {
	return emergencyWaiting.getSize();
}

int Branch::get_NumRegularWaiting()const {
	return regularWaiting.getSize();
}

Doctor* Branch::getDoctorAt(int index)const {
	Doctor* doctor = nullptr;

	if (doctors.getEntry(index, doctor)) {
		return doctor;
	}

	return nullptr;
}

Patient* Branch::getEmergencyPatientAt(int index)const {
	Patient* patient = nullptr;

	if (emergencyWaiting.getEntry(index, patient)) {
		return patient;
	}

	return nullptr;
}

Patient* Branch::getRegularPatientAt(int index)const {
	Patient* patient = nullptr;

	if (regularWaiting.getEntry(index, patient)) {
		return patient;
	}

	return nullptr;
}

bool Branch::isEmergencyWaitingEmpty()const {
	return emergencyWaiting.isEmpty();
}

bool Branch::isRegularWaitingEmpty()const {
	return regularWaiting.isEmpty();
}

Patient* Branch::removeNextEmergencyPatient() {
	Patient* patient = nullptr;

	if (emergencyWaiting.dequeue(patient)) {
		return patient;
	}

	return nullptr;
}

Patient* Branch::peekNextEmergencyPatient() {
	Patient* patient = nullptr;

	if (emergencyWaiting.peek(patient)) {
		return patient;
	}

	return nullptr;
}

Patient* Branch::removeNextRegularPatient() {
	Patient* patient = nullptr;

	if (regularWaiting.dequeue(patient)) {
		return patient;
	}

	return nullptr;
}

Patient* Branch::peekNextRegularPatient() {
	Patient* patient = nullptr;

	if (regularWaiting.peek(patient)) {
		return patient;
	}

	return nullptr;
}

bool Branch::removeEmergencyPatientByID(int patientID) {
	LinkedQueue<Patient*> tempQueue;

	Patient* patient = nullptr;
	bool removed = false;

	while (!emergencyWaiting.isEmpty()) {
		emergencyWaiting.dequeue(patient);

		if (!removed && patient != nullptr && patient->getID() == patientID) {
			removed = true;
			continue;
		}

		tempQueue.enqueue(patient);
	}

	while (!tempQueue.isEmpty()) {
		tempQueue.dequeue(patient);
		emergencyWaiting.enqueue(patient);
	}

	return removed;
}

bool Branch::removeRegularPatientByID(int patientID) {
	PriorityQueue<Patient*> tempQueue;

	Patient* patient = nullptr;
	bool removed = false;

	while (!regularWaiting.isEmpty()) {
		regularWaiting.dequeue(patient);

		if (!removed && patient != nullptr && patient->getID() == patientID) {
			removed = true;
			continue;
		}

		if (patient != nullptr) {
			int priority = -(5 * patient->getCheckInTime() + patient->getNumberOfTests());
			tempQueue.enqueue(patient, priority);
		}
	}

	while (!tempQueue.isEmpty()) {
		tempQueue.dequeue(patient);

		if (patient != nullptr) {
			int priority = -(5 * patient->getCheckInTime() + patient->getNumberOfTests());
			regularWaiting.enqueue(patient, priority);
		}
	}

	return removed;
}

void Branch::printEmergencyQueue()const {
	cout << "Emergency Queue: ";

	if (emergencyWaiting.isEmpty()) {
		cout << "Empty";
	}
	else {
		emergencyWaiting.printAll();
	}

	cout << endl;
}

void Branch::printRegularQueue()const {
	cout << "Regular Queue: ";

	if (regularWaiting.isEmpty()) {
		cout << "Empty";
	}
	else {
		regularWaiting.printAll();
	}

	cout << endl;
}

void Branch::printDoctors(int currentTime)const {
	cout << "Doctors:" << endl;

	for (int i = 0; i < doctors.getSize(); i++) {
		Doctor* doctor = nullptr;
		doctors.getEntry(i, doctor);

		if (doctor == nullptr) {
			continue;
		}

		cout << "Dr ";

		if (doctor->getSpecialization() == SENIOR) {
			cout << "S";
		}
		else {
			cout << "J";
		}

		cout << doctor->getDoctorID() << " : ";

		if (currentTime < doctor->getShiftStartTime()) {
			cout << "Shift Not Started";
		}
		else if (doctor->isOnBreak()) {
			cout << "On Break";
		}
		else if (doctor->isBusy()) {
			cout << "Busy";

			if (doctor->getCurrentPatient() != nullptr) {
				cout << " with Patient " << doctor->getCurrentPatient()->getID();
			}
		}
		else if (doctor->isReserved()) {
			cout << "Reserved";

			if (doctor->getReservedPatient() != nullptr) {
				cout << " for Patient " << doctor->getReservedPatient()->getID();
			}

			cout << " until t=" << doctor->getReservationArrivalTime();
		}
		else {
			cout << "Free";
		}

		cout << endl;
	}
}