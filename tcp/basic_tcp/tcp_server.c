#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>

int main(void){
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if(server_fd < 0){
		perror("socket");
		return 1;
	}
	struct sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_port = htons(8080);
	address.sin_addr.s_addr = INADDR_ANY;

	if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
		perror("bind");
		return 1;
	}
	// listen to connections
	listen(server_fd, 5);
	printf("Waiting for a client\n");
	int client_fd = accept(server_fd, NULL, NULL);
	printf("Client connected\n");
	
	// receive client's message
	char buffer[100];
	int n = recv(client_fd, buffer, sizeof(buffer) -1, 0);
	if(n > 0){
		buffer[n] = '\0';
		printf("Client says: %s\n", buffer);	
	}

	// send response to client
	const char msg[] = "Hello Client from Server";
	send(client_fd,  msg, strlen(msg), 0);
	close(client_fd);
	close(server_fd);
	return 0;
}
