#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int memory[100];
int address = 2000;
int processId = 1;

void userMemoryAllocation() {
    int pageIndex = 0;

    while (pageIndex < 100) {
        int units = (rand() % 30) + 1;
        int processSize = units * 80;
        int pagesNeeded = (int)ceil((double)processSize / 160);

        if (pageIndex + pagesNeeded > 100) {
            break;
        }

        for (int i = 0; i < pagesNeeded; i++) {
            memory[pageIndex + i] = processId;
        }

        int totalAllocated = pagesNeeded * 160;
        int unused = totalAllocated - processSize;

        printf("%-12d %-25d %-20d %-15d\n",
               processId, address, processSize, unused);

        pageIndex += pagesNeeded;
        address += totalAllocated;
        processId++;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        memory[i] = 0;
    }

    printf("Process Id   Starting Memory Address   Size of Process MB   Unused Space MB\n");
    printf("--------------------------------------------------------------------------\n");

    userMemoryAllocation();

    return 0;
}