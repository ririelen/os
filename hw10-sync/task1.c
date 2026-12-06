#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void * inc_no_sync() {
	for (int i = 0; i < 1000000; i++) {
		counter++;
	}
}
void * inc_mutex() {
        for (int i = 0; i < 1000000; i++) {
		pthread_mutex_lock(&mutex);
                counter++;
		pthread_mutex_unlock(&mutex);
        }
}
void * inc_spinlock() {
        for (int i = 0; i < 1000000; i++) {
                pthread_spin_lock(&spinlock);
                counter++;
                pthread_spin_unlock(&spinlock);
        }
}
int main() {
	pthread_t t1;
	pthread_t t2;
        pthread_t t3;
        pthread_t t4;
	const char* modes[] = {"No sync", "Mutex", "Spinlock"};
	void *(*fptr)();

	for (int i = 0; i < 3; i++) {
		counter = 0;
		fptr = inc_no_sync;

		if (i == 1) {
			pthread_mutex_init(&mutex, NULL);
			fptr = inc_mutex;
		} else if (i == 2) {
			pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
			fptr = inc_spinlock;
		}
		if (pthread_create(&t1, NULL, fptr, NULL) != 0) {
			perror("pthread_create");
			return 1;
		};
	        if (pthread_create(&t2, NULL, fptr, NULL) != 0) {
	                perror("pthread_create");
	                return 1;
	        };
	        if (pthread_create(&t3, NULL, fptr, NULL) != 0) {
	                perror("pthread_create");
	                return 1;
	        };
	        if (pthread_create(&t4, NULL, fptr, NULL) != 0) {
	                perror("pthread_create");
	                return 1;
	        };

		// now let's wait till all are done

		if (pthread_join(t1, NULL) != 0) {
			perror("pthread_join");
			return 1;
		};
	        if (pthread_join(t2, NULL) != 0) {
	                perror("pthread_join");
	                return 1;
	        };
	        if (pthread_join(t3, NULL) != 0) {
	                perror("pthread_join");
	                return 1;
	        };
	        if (pthread_join(t4, NULL) != 0) {
	                perror("pthread_join");
	                return 1;
	        };
                if (i == 1) {
                        pthread_mutex_destroy(&mutex);
                } else if (i == 2) {
			pthread_spin_destroy(&spinlock);
		}
		printf("\nSync mode: %s\n\n", modes[i]);
		printf("Expected: %lld\n", (long long) 1000000*4);
		printf("Actual: %lld\n", counter);
	}
}
