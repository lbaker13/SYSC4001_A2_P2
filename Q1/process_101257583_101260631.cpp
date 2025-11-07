#include <iostream>
#include <unistd.h>

int main(){
	pid_t pid = fork();
	if (pid < 0) {
		std::cout << "Fork failed" << std::endl;
		return EXIT_FAILURE;
	}
	if (pid == 0) {
		int counter2 = 0;
		for (;;) {
            std::cout << "P2 " << getpid() << ": " << counter2++ << "\n";
            sleep(1);
        }
	}
	else {
        int counter1 = 0;
        for (;;) {
            std::cout << "P1 " << getpid() << ": " << counter1++ << "\n";
            sleep(1);
        }
	}
	return EXIT_SUCCESS;

}
