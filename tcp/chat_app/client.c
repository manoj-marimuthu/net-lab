#include<stdio.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<string.h>

int main(void){
	// establish client socket and bind it to 127.0.0.1:8080
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if(sockfd < 0){
		printf("error in socket creation\n");
		return 1;
	}
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(8080);
	inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

	if(bind(sockfd, (struct sockaddr*) &addr, sizeof(addr))){
		printf("failed to bind socket to address struct\n");
	       return 1;	
	}

	// destination address struct
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(8000);
	inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
	// establish connection to server
	connect(sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr));
	printf("connected to server at port 8000 successfully\n");
	// handle non-concurrent communication (receive first, send next)
	char msg[100];
	int r;
	while(1){
		r = recv(sockfd, msg, sizeof(msg), 0);
		if(r <= 0){
			printf("chat terminated...\n");
			return 1;	
		}
		printf("SERVER: %s", msg);
		printf("You: ");
		fgets(msg, sizeof(msg), stdin);
		r = send(sockfd, msg, sizeof(msg), 0);
		if(r < 0){
			printf("chat terminated...\n");
			return 1;
		}
	}
	return 0;
}
