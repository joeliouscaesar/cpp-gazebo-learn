#include <iostream>

void intDetails(int x, int& r) {
	std::cout << "The address of int param ref is " << &x << std::endl;
	std::cout << "The address of ref param ref is " << &r << std::endl;

	std::cout << "The value of int passed is " << x << std::endl;
	std::cout << "The value of ref passed is " << r << std::endl;
}


int main() {
	
	int x {12};
	//int& r {x};
	
	std::cout << "The value of x is " << &x << std::endl;

	intDetails(x, x);

	return 0;
}
