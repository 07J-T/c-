#include<iostream>
#include<string>
#include"Axm.h"
using namespace std;
int main() {
	Axm t1;
	t1.flow();
	t1.printAxm();
	cout<<"----------"<<endl;
	Axm t2(3, 4, 5);
	t2.flow();
	t2.printAxm();
	cout<<"----------"<<endl;
	t2.set(5, 12, 13);
	t2.flow();
	t2.printAxm();
	return 0;
}