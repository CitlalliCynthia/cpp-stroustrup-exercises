#include <iostream>
#include <vector>
#include <random>
#include <stdexcept>

/*
10. How random is your default_random_engine? Write a program that takes two 
integers n and d as inputs and calls randint(n) d times, recording the result. 
Output the number of draws for each of [0:n) and “eyeball” how similar the 
counts are. Try with low values for n and with low values for d to see if 
drawing only a few random numbers causes obvious biases.
*/

int main() {

	int n, d;
	try {
		std::cout << "Introduce two numbers n and d: ";
		std::cin >> n >> d;

		if (std::cin.fail()) throw std::runtime_error("Not a valid input.");
		if (n <= 0) throw std::runtime_error("'n' must be positive.");

		std::vector<int> hist(n);

		std::default_random_engine ran{};
		std::uniform_int_distribution<int> dist{ 0, n - 1 };

		for (int i = 0; i < d; ++i) {
			++hist[dist(ran)];
		}

		for (int i = 0; i < hist.size(); ++i) {
			std::cout << i << '\t' << hist[i] << '\n';
		}
	}
	catch (const std::runtime_error& e) {
		std::cerr << "Error: " << e.what() << "\n";
	}
}