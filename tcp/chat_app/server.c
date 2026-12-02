#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<string.h>
#include<arpa/inet.h>

int main(){
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if(server_fd < 0){
		printf("unable to establish a socket to communicate\n");
		return 0;
	}
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(8000);
	inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
	if(bind(server_fd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0){
		printf("failed to bind server socket with address struct\n");
		return 1;
	}
	printf("Server running in port 8000...\n");
	int status = listen(server_fd, 5);
	if(status < 0){
		printf("stopped listening for clients\n");
		return 1;
	}	
	int client_fd = accept(server_fd, NULL, NULL);
	if(client_fd < 0){
		printf("error in client accept\n");
		return 1;
	}
	printf("A new user connected...\n");
	char msg[100];
	int r;
	while(1){
		// send message to client
		printf("You: ");
		fgets(msg, sizeof(msg), stdin);
		r = send(client_fd, msg, sizeof(msg), 0);
		if(r < 0){
			printf("chat terminated...\n");
			return 1;
		}
		// receive from client
		r = recv(client_fd, msg, sizeof(msg), 0);
		if(r < 0){
			printf("chat terminated...\n");
			return 1;
		}
		printf("CLIENT: %s", msg);

	}
	return 0;
}
