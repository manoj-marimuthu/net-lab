#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>

int main(void){
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if(sockfd < 0){
		perror("socket");
		return 1;
	}
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(8080);

	inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
	connect(sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr));
	printf("successfully connect \n");
	
	// send message
	char msg[] = "Hello Server\n";
	send(sockfd, msg, strlen(msg), 0);
	
	// receive server's response
	char buffer[1024];
	int n = recv(sockfd, buffer, sizeof(buffer) -1, 0);
	if(n > 0){
		buffer[n] = '\0';
		printf("Server says: %s\n", buffer);
	}
	close(sockfd);
	return 0;
}
