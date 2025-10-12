#include <stdio.h>
#include <unistd.h>		// for `close` function
#include <errno.h> 		// for access to `errno` variable
#include <string.h> 	// for `strerror(errno) function
#include <sys/socket.h> // for `socket` and `bind` functions
#include <netinet/in.h> // for `struct sockaddr_in`


int main() {
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in addr = {
		.sin_family = AF_INET,
		.sin_port	= ntohs(1234),
		.sin_addr.s_addr = ntohl(INADDR_LOOPBACK)
	}; // this is the address of tcpserver we created.
	int rv = connect(fd, (const struct sockaddr*)&addr, sizeof(addr));
	if( rv < 0 ) {
		printf("failed connecting to server!");
		goto handle_error;
	}
	printf("connected!");
	close(fd);
	return 0;
handle_error:
	printf("errno: %d, message: %s", errno, strerror(errno) );
	return 1;
}
