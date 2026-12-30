#include "kinematics/diff_drive.hpp"
#include <iostream>
#include <cassert>

int main() {

	std::cout <<"entered test" << std::endl;
	const char* to_parse {nullptr};
	double out  = 0.0;
	// false if to_parse is nullptr
	bool worked = kinematics::parse_double(to_parse, &out);
	assert(!worked);

	// this parse should work
	to_parse = "123.456";
	worked = kinematics::parse_double(to_parse, &out);
	assert(worked);
	assert(out == 123.456);

	// empty to_parse 
	to_parse = "";
	worked = kinematics::parse_double(to_parse, &out);
	assert(!worked);

	std::cout <<"think it worked" << std::endl;

	return 0;
}



