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
    struct sockaddr_in servaddr, cliaddr;
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    printf("UDP Echo Server dang chay tai port %d...\n", PORT);

    while (1) {
        socklen_t len = sizeof(cliaddr);
        
        int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, MSG_WAITALL, 
                         (struct sockaddr *)&cliaddr, &len);
        buffer[n] = '\0';
        
        printf("Client gui: %s\n", buffer);

        sendto(sockfd, (const char *)buffer, strlen(buffer), MSG_CONFIRM, 
               (const struct sockaddr *)&cliaddr, len);
        
        printf("Da phan hoi lai cho client.\n");
    }

    return 0;
}