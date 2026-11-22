#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>

struct arguments{
	int* array;
	int start;
};

void * sum(void * arg) {
	struct arguments* tap = (struct arguments*)arg;
	int start = tap->start;
	int psum = 0;
	for (int i = start; i < start + 5; i++) {
		psum = psum + tap->array[i];
	}
	printf("Sum of %d half = %d\n", (int)(start/5), psum);
	return NULL;
}
int main() {
	pthread_t t_1;
        pthread_t t_2;
	int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

	struct arguments t1a;
	struct arguments t2a;

	t1a.array = arr;
	t2a.array = arr;
	t1a.start = 0;
	t2a.start = 5;

	if (pthread_create(&t_1, NULL, sum, &t1a) != 0) {
		perror("pthread_create");
		return 1;
	};
        if (pthread_create(&t_2, NULL, sum, &t2a) != 0) {
                perror("pthread_create");
                return 1;
        };

	// Waiting till all the threads complete

	if (pthread_join(t_1, NULL) != 0) {
		perror("pthread_join");
		return 1;
	}
        if (pthread_join(t_2, NULL) != 0) {
                perror("pthread_join");
                return 1;
        }

	printf("Sums calculated\n");
	return 0;

}
