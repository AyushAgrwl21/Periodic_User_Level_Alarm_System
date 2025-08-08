#include "user.h"

int counter = 0;

void handler() {
    printf("Alarm triggered! Counter = %d\n", counter);
    counter++;
    sigreturn();
}

int main() {
    sigalarm(5, handler);
    while (counter < 5) {
        printf("Running main loop...\n");
        sleep(1);
    }
    printf("Test finished.\n");
    exit(0);
}
