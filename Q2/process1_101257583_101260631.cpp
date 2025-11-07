#include <iostream>
#include <unistd.h>

int main(){
	pid_t pid = fork();
	int counter = 0;
	if (pid < 0) {
		std::cout << "Fork failed" << std::endl;
		return EXIT_FAILURE;
	}
	if (pid > 0) {
		std::cout << "Parent: " << getpid() << ", Child: " << pid << std::endl;
	}
	for (;;) {
		if (pid == 0) {
			execlp("./process2", "process2", NULL);
		}
		else {
			std::cout << "Cycle number: " << counter;
			if (counter % 3 == 0) {
				std::cout << " - " << counter << " is a multiple of 3";
			}
			std::cout <<std::endl;
			counter++;
			sleep(1);
		}
	}
	return EXIT_SUCCESS;

}
