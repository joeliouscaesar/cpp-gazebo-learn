#include <iostream>
#include <string.h>
#include <cmath>

int main() {
	
	//char text[15] = "1.234";
	const char* text = "1.2345 712 INF";
	char* end {nullptr};
	double d {0.0};

	const char* text_end {text + strlen(text)};
	std::cout << "text starts at " << &text << std::endl;
	std::cout << "text ends at " << &text_end << std::endl;

	for (const char* start = text; start != text_end; start = end) {		
		std::cout << "start address is " << start << std::endl;
		d = std::strtod(start, &end);	
		std::cout << "d is " << d << " and end is " << *end << std::endl;
		if (std::isinf(d)) std::cout << "OH BOY INF!!" << std::endl;	
		else std::cout << d << " is not inf" << std::endl;
	}
	return 0;
}
