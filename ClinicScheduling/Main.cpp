#include<iostream>
using namespace std;
#include"LinkedQueue.h"
int main() {
	LinkedList<int> L;
	L.addLast(1);
	L.addLast(10);
	L.addLast(100);
	L.addLast(1000);
	L.printAll();
}