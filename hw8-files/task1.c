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
	int fds;
	int fdd;
	char buffer[100];
	int bytes_read;
	int bytes_written;
	int copied_total;
    	errno = 0;
	write(1, "Source path: ", strlen("Source path: "));
	bytes_read = read(0, buffer, sizeof(buffer)-1);
	if (bytes_read < 0) {
        	perror("read failed");
        	return 1;
    	}
	buffer[bytes_read-1] = '\0';
	fds = open(buffer, O_RDONLY);
	if (fds == -1) {
		perror("source open failed");
	}
        write(1, "Destination path: ", strlen("Destination path: "));
        bytes_read = 0;
	bytes_read = read(0, buffer, sizeof(buffer)-1);
        if (bytes_read < 0) {
                perror("read failed");
                return 1;
        }
	buffer[bytes_read-1] = '\0';
        fdd = open(buffer, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fdd == -1) {
                perror("Destination open failed");
        }
	bytes_read = 0;
	bool flag = true;
	while (flag) {
		bytes_read = read(fds, buffer, sizeof(buffer) - 1);
    		if (bytes_read == -1) {
        		perror("read failed");
        		close(fds);
			close(fdd);
        		exit(EXIT_FAILURE);
    		}
		bytes_written = write(fdd, buffer, bytes_read);
		if (bytes_written == -1) {
			perror("Write failed");
			close(fds);
			close(fdd);
			exit(1);
		}
		flag = (bytes_written > 0);
		bytes_read = 0;
		copied_total = copied_total + bytes_written;
		bytes_written = 0;
	}
	printf("Copied %d bytes\n", copied_total);
	close(fds);
	close(fdd);
}

