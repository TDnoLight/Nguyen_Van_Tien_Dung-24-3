#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char buffer[BUFFER_SIZE];
    char *hello = "Chao Server UDP!";
    struct sockaddr_in servaddr;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    while(1) {
        printf("Nhap tin nhan: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; 
        sendto(sockfd, (const char *)buffer, strlen(buffer), MSG_CONFIRM, 
               (const struct sockaddr *)&servaddr, sizeof(servaddr));
        socklen_t len = sizeof(servaddr);
        int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                         (struct sockaddr *)&servaddr, &len);
        buffer[n] = '\0';
        printf("Server phan hoi: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}