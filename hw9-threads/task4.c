#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>

void * square(void * arg) {
	int num = *((int*) arg);
	printf("%d^2 = %d\n", num, num*num);
	return NULL;
}
int main() {
	int l = 5;
	pthread_t t[5];
	int arr[5] = {1, 2, 3, 4, 5}; // fixed due to errors

	for (int i = 0; i < l; i++) {
		if (pthread_create(&(t[i]), NULL, square, (void*)(&arr[i])) != 0) {
			// finding address like that was the easiest way..
			perror("pthread_create");
			return 1;
		}
        }

	// Waiting till all the threads complete
	for (int i = 0; i < l; i++ ) {
		if (pthread_join(t[i], NULL) != 0) {
			perror("pthread_join");
			return 1;
		}
	}
	printf("Squares calculated\n");
	return 0;

}
