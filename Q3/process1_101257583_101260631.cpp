#include <iostream>
#include <sys/wait.h>
#include <unistd.h>

int main(){
	pid_t pid = fork();
	if (pid < 0) {
		std::cout << "Fork failed" << std::endl;
		return EXIT_FAILURE;
	}
	if (pid == 0) {
		execlp("./process2", "process2", NULL);
	}
	else {
		int exit_status;
		wait(&exit_status);
		if (exit_status < 0) {
			std::cout << "Wait failed" << std::endl;
			return EXIT_FAILURE;
		}
	}
	return EXIT_SUCCESS;

}
