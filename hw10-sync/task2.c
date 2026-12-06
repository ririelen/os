#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

long long balance = 0;

int mode = 0; // default
// 0 = mutex, 1 = spinlock

int length = 0; // 0 = short, 1 = long
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void * deposit() {
	for (int k = 0; k < 10000; k++) {
		if (mode == 0) {
			pthread_mutex_lock(&mutex);
		} else {
			pthread_spin_lock(&spinlock);
		}
		if (length == 1) {
			usleep(100);
		}
		balance++;
	        if (mode == 0) {
	                pthread_mutex_unlock(&mutex);
	        } else {
	                pthread_spin_unlock(&spinlock);
	        }
	}
}
void * withdraw() {
	for (int j = 0; j < 10000; j++) {
	        if (mode == 0) {
	                pthread_mutex_lock(&mutex);
	        } else {
	                pthread_spin_lock(&spinlock);
	        }
	        if (length == 1) {
	                usleep(100);
	        }
	        balance--;
	        if (mode == 0) {
	                pthread_mutex_unlock(&mutex);
	        } else {
	                pthread_spin_unlock(&spinlock);
        	}
	}
}
int main(int argc, char *argv[]) {
	if (argc <= 1) {
		printf("Usage: %s [mutex|spin]\n", argv[0]);
		return 1;
	}
	printf("Mode: %s\n", argv[1]);
	if (strcmp(argv[1], "mutex") == 0) {
		mode = 0;
		pthread_mutex_init(&mutex, NULL);
	} else if (strcmp(argv[1], "spin") == 0) {
		mode = 1;
		pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
	} else {
		printf("Usage: %s [mutex|spin]\n", argv[0]);
	}
	for (int i = 0; i < 2; i++) {
		time_t t;
		t = time(NULL);
		if (i == 0) {
			printf("Short mode\n");
		} else {
			printf("Long mode\n");
			length = 1;
		}
		pthread_t d1;
		pthread_t d2;
		pthread_t d3;
		pthread_t w1;
		pthread_t w2;
		pthread_t w3;
		if (pthread_create(&d1, NULL, deposit, NULL) != 0) {
			perror("pthread_create");
			return 1;
		};
                if (pthread_create(&d2, NULL, deposit, NULL) != 0) {
                        perror("pthread_create");
                        return 1;
                };
                if (pthread_create(&d3, NULL, deposit, NULL) != 0) {
                        perror("pthread_create");
                        return 1;
                };
                if (pthread_create(&w1, NULL, withdraw, NULL) != 0) {
                        perror("pthread_create");
                        return 1;
                };
                if (pthread_create(&w2, NULL, withdraw, NULL) != 0) {
                        perror("pthread_create");
                        return 1;
                };
                if (pthread_create(&w3, NULL, withdraw, NULL) != 0) {
                        perror("pthread_create");
                        return 1;
                };
		if (pthread_join(d1, NULL) != 0) {
			perror("pthread_join");
			return 1;
		};
		if (pthread_join(d2, NULL) != 0) {
			perror("pthread_join");
			return 1;
		};
		if (pthread_join(d3, NULL) != 0) {
			perror("pthread_join");
			return 1;
		};
                if (pthread_join(w1, NULL) != 0) {
                        perror("pthread_join");
                        return 1;
                };
                if (pthread_join(w2, NULL) != 0) {
                        perror("pthread_join");
                        return 1;
                };
                if (pthread_join(w3, NULL) != 0) {
                        perror("pthread_join");
                        return 1;
                };
		if (mode == 0) {
			pthread_mutex_destroy(&mutex);
		} else {
			pthread_spin_destroy(&spinlock);
		}
		double time_taken = difftime(time(NULL), t);
		printf("Balance: %lld\n", balance);
		printf("Time: %0.f seconds\n\n", time_taken);
	}
}
