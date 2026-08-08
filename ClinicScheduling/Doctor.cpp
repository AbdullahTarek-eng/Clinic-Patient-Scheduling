#include "Doctor.h"

Doctor::Doctor(int id, int branch, DoctorType type, int shiftStart, int breakAfterValue, int breakDurationValue) {
	doctorID = id;
	branchNumber = branch;
	specialization = type;
	shiftStartTime = shiftStart;
	breakAfter = breakAfterValue;
	breakDuration = breakDurationValue;

	busy = false;
	onBreak = false;
	reserved = false;
	patientsServed = 0;
	currentPatient = nullptr;
	reservedPatient = nullptr;
	reservationArrivalTime = -1;
}

int Doctor::getDoctorID()const {
	return doctorID;
}

int Doctor::getBranchNumber()const {
	return branchNumber;
}

DoctorType Doctor::getSpecialization()const {
	return specialization;
}

int Doctor::getShiftStartTime()const {
	return shiftStartTime;
}

int Doctor::getBreakAfter()const {
	return breakAfter;
}

int Doctor::getBreakDuration()const {
	return breakDuration;
}

int Doctor::getPatientsServed()const {
	return patientsServed;
}

Patient* Doctor::getCurrentPatient()const {
	return currentPatient;
}

Patient* Doctor::getReservedPatient()const {
	return reservedPatient;
}

int Doctor::getReservationArrivalTime()const {
	return reservationArrivalTime;
}

bool Doctor::isBusy()const {
	return busy;
}

bool Doctor::isOnBreak()const {
	return onBreak;
}

bool Doctor::isReserved()const {
	return reserved;
}

void Doctor::setBusy(bool state) {
	busy = state;
}

void Doctor::setOnBreak(bool state) {
	onBreak = state;
}

void Doctor::setCurrentPatient(Patient* patient) {
	currentPatient = patient;
}

void Doctor::incrementPatientsServed() {
	patientsServed++;
}

void Doctor::reserveForTransfer(Patient* patient, int arrivalTime) {
	reserved = true;
	reservedPatient = patient;
	reservationArrivalTime = arrivalTime;
}

void Doctor::clearReservation() {
	reserved = false;
	reservedPatient = nullptr;
	reservationArrivalTime = -1;
}