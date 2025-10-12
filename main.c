#include <stdio.h>
#include <unistd.h>		// for `close` function
#include <errno.h> 		// for access to `errno` variable
#include <string.h> 	// for `strerror(errno) function
#include <sys/socket.h> // for `socket` and `bind` functions
#include <netinet/in.h> // for `struct sockaddr_in`
#include <arpa/inet.h>  // for `inet_ntop` converting ip binary to string 

int main() {
	int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	if ( sock_fd < 0 ) {
		printf("socket creation failed\n");
		goto handle_error;
	}
	struct sockaddr_in addr = {};
	addr.sin_family = AF_INET;	   // IP protocol
	addr.sin_port	= htons(1234); // port
	addr.sin_addr.s_addr = htonl(0); // for 0.0.0.0 wildcard ip
	int rv = bind(sock_fd, (const struct sockaddr*)&addr, sizeof(addr) );
	if( rv < 0 ) {
		printf("binding socket to address failed!\n");
		goto handle_error;
	}
	rv = listen(sock_fd, SOMAXCONN);
	if( rv < 0 ) {
		printf("error listening.\n");
		goto handle_error;
	}
	while(1) {
		struct sockaddr_in client_addr = {};
		socklen_t addrlen = sizeof(client_addr);
		printf("accepting...\n");
		int connfd = accept(
				sock_fd,
				(struct sockaddr*)&client_addr,
				&addrlen
			);
		if( connfd < 0 ) {
			printf("accepting connection failed\n");
			goto handle_error;
		}
		char ip_str[INET_ADDRSTRLEN];  // buffer for IP string
		inet_ntop(AF_INET, &(client_addr.sin_addr),ip_str, INET_ADDRSTRLEN);
		printf("connection established: %s:%d\n", ip_str, client_addr.sin_port);
		close(connfd);
	};
	return 0;
handle_error:
	printf("errno: %d, str: %s\n",errno, strerror(errno) );
	return 1;
}
