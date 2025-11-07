#include <iostream>
#include <unistd.h>
#include "shared_mem.hpp"
#include <sys/shm.h>
#include <cstdio>
#include <sys/wait.h>
#include <sys/sem.h>

union semun{int val;};

int lock(int semid){ 
	sembuf op{0,-1,SEM_UNDO};
	return semop(semid,&op,1); 
}

int unlock(int semid){
	sembuf op{0,+1,SEM_UNDO};
	return semop(semid,&op,1);
}

int main() {
    
    int var_id = shmget(IPC_PRIVATE, sizeof(ShMData), 0666);
    auto* p = (ShMData*)shmat(var_id, nullptr, 0);

    int semid = semget(IPC_PRIVATE, 1, 0666 | IPC_CREAT);
    union semun arg;
    arg.val = 1; 
    semctl(semid, 0, SETVAL, arg);

    lock(semid);
    p->counter = 0;
    p->multiple = 3;
    unlock(semid);
    pid_t pid = fork();
    if (pid < 0) {
		std::cout << "Fork failed" << std::endl;
		return EXIT_FAILURE;
	}
    if (pid == 0) {
        char var_id_str[20];
        sprintf(var_id_str, "%d", var_id);
        char semid_str[20];
        sprintf(semid_str, "%d", semid);
        execl("./process2", "process2", var_id_str, semid_str, nullptr);
    }

    for (;;) {
        lock(semid);
        int counter1 = p->counter;
        int multiple1 = p->multiple;
        unlock(semid);
        if (counter1 % multiple1 == 0) {
            std::cout << "Process 1: " << counter1<< " – " << counter1 << " is a multiple of " << multiple1 << "\n";
        } 
        else {
            std::cout << "Process 1: " << counter1 << "\n";
        }
	    lock(semid);
        p->counter = p->counter + 1;
	    unlock(semid);
        sleep(1);

        lock(semid);
        int curr_count = p->counter;
        unlock(semid);

        if (curr_count > 500){
            break;
        }
    }

    int exit_status;
    wait(&exit_status);
    shmdt(p);
    shmctl(var_id, IPC_RMID, nullptr);
    semctl(semid, 0, IPC_RMID);
}
