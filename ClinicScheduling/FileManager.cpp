#include "FileManager.h"
#include "SimulationEngine.h"
#include "Patient.h"
#include <fstream>
#include <iomanip>

using namespace std;

FileManager::FileManager() {
	totalPatients = 0;
	totalRegularPatients = 0;
	totalEmergencyPatients = 0;
	numBranches = 0;
	setupDuration = 0;
	wrapupDuration = 0;
	seniorPerTest = 0;
	juniorPerTest = 0;
	autoEscalationLimit = 0;
	nextDoctorId = 1;
	distanceTable = nullptr;
}

Branch* FileManager::findBranchByNumber(int number)const {
	Branch* current = nullptr;

	for (int i = 0; i < branches.getSize(); i++) {
		branches.getEntry(i, current);

		if (current != nullptr && current->get_Branchnumber() == number) {
			return current;
		}
	}

	return nullptr;
}

FileManager::~FileManager() {
	Event* e = nullptr;

	while (!events.isEmpty()) {
		events.dequeue(e);
		delete e;
	}

	Branch* branch = nullptr;

	while (!branches.isEmpty()) {
		branches.removeFirst(branch);
		delete branch;
	}

	if (distanceTable != nullptr) {
		for (int i = 0; i < numBranches; i++) {
			delete[] distanceTable[i];
		}

		delete[] distanceTable;
		distanceTable = nullptr;
	}
}

bool FileManager::loadFile(const string& fileName) {
	ifstream inFile(fileName);

	if (!inFile.is_open()) {
		return false;
	}

	if (distanceTable != nullptr) {
		for (int i = 0; i < numBranches; i++) {
			delete[] distanceTable[i];
		}

		delete[] distanceTable;
		distanceTable = nullptr;
	}

	totalPatients = 0;
	totalRegularPatients = 0;
	totalEmergencyPatients = 0;
	nextDoctorId = 1;

	inFile >> numBranches
		>> setupDuration
		>> wrapupDuration
		>> seniorPerTest
		>> juniorPerTest;

	if (!inFile) {
		inFile.close();
		return false;
	}

	int* doctorsPerBranch = new int[numBranches];

	for (int i = 0; i < numBranches; i++) {
		inFile >> doctorsPerBranch[i];

		Branch* newBranch = new Branch(i + 1);
		branches.addLast(newBranch);
	}

	for (int i = 0; i < numBranches; i++) {
		for (int j = 0; j < doctorsPerBranch[i]; j++) {
			int branchNumber;
			char specChar;
			int shiftStart;
			int breakAfter;
			int breakDuration;

			inFile >> branchNumber
				>> specChar
				>> shiftStart
				>> breakAfter
				>> breakDuration;

			DoctorType type;

			if (specChar == 'S') {
				type = DoctorType::SENIOR;
			}
			else {
				type = DoctorType::JUNIOR;
			}

			Doctor* newDoctor = new Doctor(
				nextDoctorId,
				branchNumber,
				type,
				shiftStart,
				breakAfter,
				breakDuration
			);

			nextDoctorId++;

			Branch* branch = findBranchByNumber(branchNumber);

			if (branch != nullptr) {
				branch->Add_Doctor(newDoctor);
			}
			else {
				delete newDoctor;
			}
		}
	}

	delete[] doctorsPerBranch;

	inFile >> autoEscalationLimit;

	int numEvents;
	inFile >> numEvents;

	for (int i = 0; i < numEvents; i++) {
		char eventLetter;
		inFile >> eventLetter;

		if (eventLetter == 'C') {
			char patientType;
			int timestamp;
			int id;
			int branchNumber;
			int tests;

			inFile >> patientType
				>> timestamp
				>> id
				>> branchNumber
				>> tests;

			totalPatients++;

			if (patientType == 'R') {
				totalRegularPatients++;
			}
			else if (patientType == 'E') {
				totalEmergencyPatients++;
			}

			Event* checkIn = new CheckInEvent(
				'C',
				patientType,
				id,
				timestamp,
				branchNumber,
				tests
			);

			events.enqueue(checkIn);
		}
		else if (eventLetter == 'L') {
			int timestamp;
			int id;

			inFile >> timestamp >> id;

			Event* leave = new LeaveEvent(
				'L',
				id,
				timestamp
			);

			events.enqueue(leave);
		}
		else if (eventLetter == 'U') {
			int timestamp;
			int id;

			inFile >> timestamp >> id;

			Event* urgent = new UrgentEvent(
				'U',
				id,
				timestamp
			);

			events.enqueue(urgent);
		}
	}

	int firstDistance;

	if (inFile >> firstDistance) {
		distanceTable = new int* [numBranches];

		for (int i = 0; i < numBranches; i++) {
			distanceTable[i] = new int[numBranches];
		}

		distanceTable[0][0] = firstDistance;

		for (int i = 0; i < numBranches; i++) {
			for (int j = 0; j < numBranches; j++) {
				if (i == 0 && j == 0) {
					continue;
				}

				inFile >> distanceTable[i][j];

				if (!inFile) {
					for (int k = 0; k < numBranches; k++) {
						delete[] distanceTable[k];
					}

					delete[] distanceTable;
					distanceTable = nullptr;

					inFile.close();
					return false;
				}
			}
		}
	}

	inFile.close();
	return true;
}

bool FileManager::writeOutput(const string& fileName, const SimulationEngine& engine)const {
	ofstream outFile(fileName);

	if (!outFile.is_open()) {
		return false;
	}

	int completedCount = engine.getCompletedCount();
	Patient** sortedPatients = nullptr;

	if (completedCount > 0) {
		sortedPatients = new Patient * [completedCount];

		for (int i = 0; i < completedCount; i++) {
			sortedPatients[i] = engine.getCompletedPatientAt(i);
		}

		for (int i = 1; i < completedCount; i++) {
			Patient* key = sortedPatients[i];
			int j = i - 1;

			while (j >= 0) {
				Patient* current = sortedPatients[j];
				bool moveCurrent = false;

				if (current->getFinishTime() > key->getFinishTime()) {
					moveCurrent = true;
				}
				else if (
					current->getFinishTime() == key->getFinishTime() &&
					current->getNumberOfTests() > key->getNumberOfTests()
					) {
					moveCurrent = true;
				}
				else if (
					current->getFinishTime() == key->getFinishTime() &&
					current->getNumberOfTests() == key->getNumberOfTests() &&
					current->getID() > key->getID()
					) {
					moveCurrent = true;
				}

				if (!moveCurrent) {
					break;
				}

				sortedPatients[j + 1] = sortedPatients[j];
				j--;
			}

			sortedPatients[j + 1] = key;
		}
	}

	outFile << "FT ID CT WT VT" << endl;

	long long totalWait = 0;
	long long totalVisit = 0;

	for (int i = 0; i < completedCount; i++) {
		Patient* patient = sortedPatients[i];

		if (patient == nullptr) {
			continue;
		}

		outFile
			<< patient->getFinishTime() << " "
			<< patient->getID() << " "
			<< patient->getCheckInTime() << " "
			<< patient->getWaitingTime() << " "
			<< patient->getVisitTime()
			<< endl;

		totalWait += patient->getWaitingTime();
		totalVisit += patient->getVisitTime();
	}

	outFile
		<< "Patients: " << totalPatients
		<< " [Emergency: " << totalEmergencyPatients
		<< ", Regular: " << totalRegularPatients
		<< "]" << endl;

	outFile << "Branches: " << numBranches << endl;

	for (int i = 0; i < branches.getSize(); i++) {
		Branch* branch = nullptr;
		branches.getEntry(i, branch);

		if (branch == nullptr) {
			continue;
		}

		int seniorCount = 0;
		int juniorCount = 0;

		for (int j = 0; j < branch->get_NumDoctors(); j++) {
			Doctor* doctor = branch->getDoctorAt(j);

			if (doctor == nullptr) {
				continue;
			}

			if (doctor->getSpecialization() == DoctorType::SENIOR) {
				seniorCount++;
			}
			else {
				juniorCount++;
			}
		}

		outFile
			<< "Branch " << branch->get_Branchnumber()
			<< ": Doctors: " << branch->get_NumDoctors()
			<< " [Senior: " << seniorCount
			<< ", Junior: " << juniorCount
			<< "]" << endl;
	}

	double averageWait = 0.0;
	double averageVisit = 0.0;

	if (completedCount > 0) {
		averageWait = static_cast<double>(totalWait) / completedCount;
		averageVisit = static_cast<double>(totalVisit) / completedCount;
	}

	double autoEscalatedPercentage = 0.0;

	if (totalRegularPatients > 0) {
		autoEscalatedPercentage =
			(static_cast<double>(engine.getTotalAutoEscalated()) /
				totalRegularPatients) * 100.0;
	}

	outFile << fixed << setprecision(2);

	outFile
		<< "Avg Wait = " << averageWait
		<< ", Avg Visit = " << averageVisit
		<< endl;

	outFile
		<< "Auto-escalated: "
		<< autoEscalatedPercentage
		<< "%" << endl;

	delete[] sortedPatients;

	outFile.close();
	return true;
}

int FileManager::getSetupDuration()const {
	return setupDuration;
}

int FileManager::getWrapupDuration()const {
	return wrapupDuration;
}

int FileManager::getSeniorPerTest()const {
	return seniorPerTest;
}

int FileManager::getJuniorPerTest()const {
	return juniorPerTest;
}

int FileManager::getAutoEscalationLimit()const {
	return autoEscalationLimit;
}

int FileManager::getNumBranches()const {
	return numBranches;
}

bool FileManager::hasDistanceTable()const {
	return distanceTable != nullptr;
}

int FileManager::getDistance(int fromBranch, int toBranch)const {
	if (distanceTable == nullptr) {
		return -1;
	}

	if (fromBranch<1 || fromBranch>numBranches) {
		return -1;
	}

	if (toBranch<1 || toBranch>numBranches) {
		return -1;
	}

	return distanceTable[fromBranch - 1][toBranch - 1];
}

LinkedList<Branch*>* FileManager::getBranches() {
	return &branches;
}

LinkedQueue<Event*>* FileManager::getEvents() {
	return &events;
}