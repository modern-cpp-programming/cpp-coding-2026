#include <iostream>
#include <iomanip>	// io manipulators

int main() {
	const double PI{3.14159};

	int radius{10};

	radius = 20; // assign
	radius = radius + 5; // assign with expression
	radius += 1; // assign with expression
	radius++;
	++radius;

	double circumference{2 * PI * radius};
	double area{PI * radius * radius};

	std::cout << std::fixed << std::setprecision(2);
	std::cout << "Circumference: " << circumference << std::endl
	 	<< "Area: " << area << std::endl;

		return 0;
}