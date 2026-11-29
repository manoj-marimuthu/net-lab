#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<inttypes.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<linux/if_packet.h>
#include<linux/if_ether.h>
#include<unistd.h>
#include<net/if.h>

uint16_t checksum(const uint8_t* data, size_t len){
	uint32_t sum = 0;
	for(size_t i =0; i + 1 < len; i += 2){
		uint16_t word = ((uint16_t) data[i] << 8) | data[i+1];
		sum += word;
	}

	if(len % 2 != 0){
		sum += data[len - 1] << 8;	
	}
	// if carry, add them back into the 16 bit space
	while(sum >> 16){
		sum = (sum & 0xFFFF) + (sum >> 16);	
	}
	return (uint16_t) ~sum;
}

int main(void){
	uint8_t packet[] = {
		// ethernet header
		// destination MAC address (0 init)
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		// source MAC address (0 init)
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		// eth type
		0x08, 0x00,
		// IPv4 header
		// version + Internet header length
		0x45,
		// DSCP
		0x00,
		// total length
		0x00, 0x20,
		// identification
		0x00, 0x01,
		// flags and fragment offset
		0x40, 0x00,
		// TTL
		0x40,
		// Protocol
		0x01,
		// initial checksum
		0x00, 0x00,
		// src ip
		0x00, 0x00, 0x00, 0x00,
		// dest ip
		0x00, 0x00, 0x00, 0x00,
		// ICMP header
		// type
		0x08,
		// code
		0x00,
		// checksum (0 init)
		0x00, 0x00,
		// identifier
		0x12, 0x34,
		// sequence
		0x00, 0x01,
		// payload
		0x00, 0x01, 0x02, 0x03
	};
	char info[100];
	printf("Send an ICMP request (manually constructed ethernet/ip/icmp headers):\n");
	uint8_t src_ip[4];
	printf("Enter source ipv4 address:");
	scanf("%s",info);
	inet_pton(AF_INET,info, src_ip);
	uint8_t src_mac[6];
	printf("Enter source MAC address (use ':' separated hex values):");
	scanf("%s",info);
	int matched = sscanf(info,
		"%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
		&src_mac[0], &src_mac[1], &src_mac[2],
		&src_mac[3], &src_mac[4], &src_mac[5]
	);
	if(matched == 0){
		printf("Invalid MAC address provided\n");
		return 1;
	}
	uint8_t dest_ip[4];
	printf("Enter destination ipv4 address:");
	scanf("%s",info);
	inet_pton(AF_INET, info, dest_ip);
	uint8_t dest_mac[6];
	printf("Enter destination MAC address:");
	scanf("%s",info);
	matched = sscanf(info,
		"%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
		&dest_mac[0], &dest_mac[1], &dest_mac[2],
		&dest_mac[3], &dest_mac[4], &dest_mac[5]
	);
	if(matched == 0){
		printf("Invalid MAC address provided\n");
		return 1;
	}
	// write addresses into packet
	memcpy(packet, dest_mac, 6);
	memcpy(packet + 6, src_mac, 6);
	memcpy(packet + 26, src_ip, 4);
	memcpy(packet + 30, dest_ip, 4);

	// add checksum
	uint16_t icmp_checksum = checksum(packet + 34,12);
	packet[36] = icmp_checksum >> 8;
	packet[37] = icmp_checksum & 0xFF;

	uint16_t ip_checksum = checksum(packet + 14, 20);
	packet[24] = ip_checksum >> 8;
	packet[25] = ip_checksum & 0xFF;

	// sockets, addressing and transmission
	int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_IP));
	if(sockfd < 0){
		perror("socket");
		return 1;
	}
	struct sockaddr_ll addr = {0};
	addr.sll_family = AF_PACKET;
	addr.sll_ifindex = if_nametoindex("eth0");
	addr.sll_protocol = htons(ETH_P_IP);
	addr.sll_halen = ETH_ALEN;
	if(addr.sll_ifindex == 0){
		perror("if_nametoindex");
		return 1;
	}
	memcpy(addr.sll_addr, dest_mac, 6);
	ssize_t t = sendto(
				sockfd,
				packet,
				sizeof(packet),
				0,
				(struct sockaddr*) &addr,
				sizeof(addr)
			);
	if(t < 0){
		perror("sendto");
		return 1;
	}else{
		printf("SENT %zu bytes\n", (size_t) t);
	}
	
	// receive ICMP reply
	unsigned char buffer[1000];
	while(1){
		ssize_t r = recvfrom(
					sockfd,
					buffer,
					sizeof(buffer),
					0,
					NULL,
					NULL
		);
		if(r < 0){
			perror("recvfrom");
			return 1;
		}
		printf("Received %zu bytes as a possible reply\n", (size_t) r);
		if(buffer[23] == 0x01 && buffer[34] == 0x00){
		    printf("Type = IP (%02X)", buffer[23]);
		    printf("ICMP type = ICMP reply (%02X)", buffer[34]);
			break; 
		}
		else{
			continue;
		}
	}
	close(sockfd);

	return 0;
}
