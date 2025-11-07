#include <iostream>
#include <unistd.h>
#include "shared_mem.hpp"
#include <sys/shm.h>
#include <cstdio>
#include <sys/wait.h>

int main() {
    int var_id = shmget(IPC_PRIVATE, sizeof(ShMData), 0666);
    auto* p = (ShMData*)shmat(var_id, nullptr, 0);
    
    p->counter = 0;
    p->multiple = 3;

    pid_t pid = fork();
    if (pid < 0) {
		std::cout << "Fork failed" << std::endl;
		return EXIT_FAILURE;
	}
    if (pid == 0) {
        char var_id_str[20];
        sprintf(var_id_str, "%d", var_id);
        execl("./process2", "process2", var_id_str, nullptr);
    }
    for (;;) {
		if (p->counter % p->multiple == 0) {
            std::cout << "Process 1: " << p->counter<< " – " << p->counter << " is a multiple of " << p->multiple << "\n";
        } 
        else {  
            std::cout << "Process 1: " << p->counter << "\n";
        }
        p->counter = p->counter + 1;
        sleep(1);

        if (p->counter > 500){
            break;
        }
    }

    int exit_status;
    wait(&exit_status);
    shmdt(p);
    shmctl(var_id, IPC_RMID, nullptr);
}
