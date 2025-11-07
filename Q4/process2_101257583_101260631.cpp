#include <iostream>
#include <unistd.h>
#include <sys/shm.h>
#include <cstdlib>
#include "shared_mem.hpp"

int main(int argc, char* argv[]) {
    int var_id = atoi(argv[1]);
    auto* p = (ShMData*)shmat(var_id, nullptr, 0);

    while (p->counter < 100) {
        sleep(1);
    }

    while (p->counter <= 500) {
	if (p->counter % p->multiple == 0) {
            std::cout << "Process 2: " << p->counter<< " – " << p->counter << " is a multiple of " << p->multiple << "\n";
        } 
        else {
            std::cout << "Process 2: " << p->counter << "\n";
        }
	    sleep(1);
    }
    shmdt(p);
    return 0;
}
