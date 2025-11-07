
#include <iostream>
#include <unistd.h>
#include <sys/shm.h>
#include <cstdlib>
#include "shared_mem.hpp"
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

int main(int argc, char* argv[]) {

    int semid = atoi(argv[2]);
    int var_id = atoi(argv[1]);

    auto* p = (ShMData*)shmat(var_id, nullptr, 0);

    while (true) {
		lock(semid);
		int counter2 =  p->counter;
		unlock(semid);
		if (counter2  >= 100){
			break;
		}
		sleep(1);
    }

	for (;;) {
		lock(semid);
		int counter2 = p->counter;
		int multiple2 = p->multiple;
		unlock(semid);

		if (counter2 % multiple2 == 0) {
				std::cout << "Process 2: " << counter2<< " – " << counter2 << " is a multiple of " << multiple2 << "\n";
		} 
		else {
				std::cout << "Process 2: " << counter2 << "\n";
		}
		sleep(1);

		lock(semid);
		int curr_count = p->counter;
		unlock(semid);

		if (curr_count > 500){
				break;
		}
	}

	shmdt(p);
	return 0;
}