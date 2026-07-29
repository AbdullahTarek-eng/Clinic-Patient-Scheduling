#pragma once
#include <string>
using namespace std;
class Patient{
private:
	string patientName;
	int patientAge;
	int patientSeverity;
	string patientSex;
public:
	Patient(const string& nameValue, int ageValue, int severityValue, const string& sexValue){
		patientName = nameValue;
		patientAge = ageValue;
		patientSeverity = severityValue;
		patientSex = sexValue;
	}
	string getName() const{
		return patientName;
	}
	int getAge() const{
		return patientAge;
	}
	int getSeverity() const{
		return patientSeverity;
	}
	string getSex() const{
		return patientSex;
	}
	void setName(const string& nameValue){
		patientName = nameValue;
	}
	void setAge(int ageValue){
		patientAge = ageValue;
	}
	void setSeverity(int severityValue){
		patientSeverity = severityValue;
	}
	void setSex(const string& sexValue){
		patientSex = sexValue;
	}
};