#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <errno.h>

// Maximum port number to scan - keeping it reasonable for testing
#define MAX_PORT 1000

// Global variable to store the target IP address
char *host_ip;

// Validate command line arguments
void check_args(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: ./scanner <ip>\n");
        exit(1);
    }
    host_ip = argv[1];
}

int main(int argc, char *argv[]) {
    check_args(argc, argv);
    
    printf("Scanning %s (ports 1-%d)...\n\n", host_ip, MAX_PORT);
    
    // Iterate through each port
    for(int i = 1; i <= MAX_PORT; i++) {
        // Progress indicator every 50 ports
        if (i % 50 == 0) {
            printf("Progress: %d/%d ports scanned...\r", i, MAX_PORT);
            fflush(stdout);
        }
        
        // Create TCP socket
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket failed");
            continue;
        }
        
        // Set connection timeout to prevent hanging on filtered ports
        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        
        // Set up connection details
        struct sockaddr_in target;
        target.sin_family = AF_INET;
        target.sin_port = htons(i);
        
        // Convert IP string to binary form
        if (inet_pton(AF_INET, host_ip, &target.sin_addr) <= 0) {
            perror("Invalid IP");
            close(sock);
            return 1;
        }
        
        // Attempt to connect to the port
        int result = connect(sock, (struct sockaddr*)&target, sizeof(target));
        
        // If connection succeeds, port is open
        if (result == 0) {
            printf("\n[+] Port %d is OPEN!\n", i);
        }
        
        close(sock);
    }
    
    printf("\n\nScan complete!\n");
    return 0;
}