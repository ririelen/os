#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>

void * tf(void * arg) {
	pthread_t tid = pthread_self();
	for (int i = 1; i < 6; i++) {
		printf("%d     %jd\n", i, tid);
	}
	return NULL;
}
int main() {
	pthread_t t_1;
        pthread_t t_2;
        pthread_t t_3;

	if (pthread_create(&t_1, NULL, tf, NULL) != 0) {
		perror("pthread_create");
		return 1;
	};
        if (pthread_create(&t_2, NULL, tf, NULL) != 0) {
                perror("pthread_create");
                return 1;
        };
        if (pthread_create(&t_3, NULL, tf, NULL) != 0) {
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
        if (pthread_join(t_3, NULL) != 0) {
                perror("pthread_join");
                return 1;
        }
	printf("All threads done\n");
	return 0;

}
