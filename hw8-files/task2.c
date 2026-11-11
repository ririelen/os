#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

extern int errno;

int main() {
	int fd;
	char buffer[100];
	int bytes_read;
    	errno = 0;
        fd = open("data.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
                perror("open failed");
		return 1;
	}
	write(fd, "ABCDEFGHIJKLMNOPQRSTUVWXYZ", 26);
	close(fd);
        fd = open("data.txt", O_RDWR);
        if (fd == -1) {
                perror("open failed");
                return 1;
        }
	int size = lseek(fd, 0, SEEK_END);
	printf("Initial size: %d bytes\n", size);
	if (ftruncate(fd, 10) == -1) {
        	perror("ftruncate");
        	close(fd);
        	return 1;
    	}
	size = lseek(fd, 0, SEEK_END);
        printf("Truncated size: %d bytes\n", size);
	lseek(fd, 0, SEEK_SET);
	while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        	write(STDOUT_FILENO, buffer, bytes_read);
    	}
	write(STDOUT_FILENO, "\n", 1);
	close(fd);
	return 0;
}

