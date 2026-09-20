#include <iostream>
#include <string>

int main(){
	std::string name;

	std::cout << "What is your name: ";
	std::cin >> name;

	std::cout << "Hello Mr. " << name << std::endl;

	return 0;
}
