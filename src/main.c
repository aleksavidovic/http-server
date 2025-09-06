#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

typedef enum {
	INVALID = -1,
	GET
} HTTP_Method_t;

typedef struct {
	char* uri;
	HTTP_Method_t method;	
} HTTP_Request_t;

void* handle_client(void* arg) {
	int *client_sock_ptr = (int *)arg;
	int client_sockfd = *client_sock_ptr;
	free(client_sock_ptr);

	char buffer[BUFFER_SIZE];

	size_t received_bytes;
	if ( (received_bytes = read(client_sockfd, buffer, BUFFER_SIZE) ) < 0 ) {
		perror("Error receiving data on socket");
		return NULL;
	} else {
		printf("Received data: [%s]\n", buffer);
	}
	HTTP_Request_t request = {0};

	// Parse HTTP
	char* method = strtok(buffer, " ");
	char* uri = strtok(NULL, " ");
	// strcpy(request.uri, uri);
	if (strcmp(method, "GET") == 0) {
		request.method = GET;
	}
	printf("Request received.\n");
	char* resp;

	if (request.method == GET) {
		if (strcmp(uri, "/home.html") == 0) {
			resp = 
				"HTTP/1.1 200 OK\n"
				"Content-Type: text/html\n"
				"\n"
				"<html><body><h1>Hello, World!</h1></body></html>";
		}
	}

	if ( write(client_sockfd, resp, strlen(resp)) < 0 ) {
		perror("ERROR sending data");
		return NULL;
	}

	if ( close(client_sockfd) < 0 ) {
		perror("ERROR closing the socket");
		return NULL;
	}
	return (void*)"Connection closed successfully.";
}

int main(void) {
	printf("HTTP server started.\n");

	int sockfd;
	struct sockaddr_in server_addr = {
		.sin_family			= AF_INET,
		.sin_port			= htons(8080),
		.sin_addr.s_addr	= INADDR_ANY
	};

	if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
		perror("ERROR opening socket.");
		exit(1);
	}
	// setsockopt()
	setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

	struct sockaddr_in client_addr = {0};
	socklen_t client_len;
	int client_sockfd;

	if ( bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0 ) {
		perror("ERROR binding socket");
		exit(1);
	} else {
		printf("Socket bind successful.\n");
	}

	if ( listen(sockfd, 10) < 0 ) {
		perror("ERROR listening on socket");
		exit(1);
	} else {
		printf("Listening...\n");
	}
	pthread_t client_handler_thread;

	while(1) {
		client_len = sizeof(client_addr);
		client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
		
		if (client_sockfd < 0) {
			perror("ERROR accepting connection");
		} else {
			printf("Connection accepted successfully.\n");
		}

		int *new_sock = (int *)malloc(sizeof(int));
		*new_sock = client_sockfd;

		pthread_create(&client_handler_thread, NULL, handle_client, (void*)new_sock);


	}
	return 0;
}
