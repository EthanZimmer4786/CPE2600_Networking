/**********************************************
*  Filename: client.c
*  Description: Basic TCP comms
*  Author: Ethan Zimmer
*  Date: 12/2/2026
***********************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF 128

static char buffer[MAX_BUF];
static int ret;

static int get_server_socket(char* ip, const int port)
{
  // Create socket
  const int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (sock < 0)
  {
    perror("socket");
    exit(1);
  }

  // Create socket address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(port),
  };
  inet_pton(AF_INET, ip, &server_addr.sin_addr);

  // Connect to server
  ret = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (ret < 0)
  {
    perror("connect");
    exit(1);
  }

  // Return socket file descriptor
  return sock;
}


int main (void)
{
  // Request server ip

  printf("Enter Server IP: ");
  char server_ip[32];
  if (fgets(server_ip, sizeof(server_ip), stdin) == NULL)
  {
    perror("server ip");
    exit(1);
  }
  // Remove the trailing newline character
  server_ip[strcspn(server_ip, "\n")] = '\0';

  // Request server socket

  printf("Enter Server Socket: ");
  if (fgets(buffer, sizeof(buffer), stdin) == NULL)
  {
    perror("server socket");
    exit(1);
  }
  // Parse int
  const int server_port = strtol(buffer, NULL, 10);

  // Initialize client
  const int sock = get_server_socket(server_ip, server_port);
  printf("Connected successfully\n\n");

  // Request account number

  printf("Enter Account Number: ");
  if (fgets(buffer, sizeof(buffer), stdin) == NULL)
  {
    perror("account number");
    exit(1);
  }
  // Parse int
  const int account_number = strtol(buffer, NULL, 10);

  // Send account number to server
  sprintf(buffer, "open %d", account_number);
  write(sock, buffer, MAX_BUF);
  read(sock, buffer, MAX_BUF);
  printf("Server: %s\n", buffer);

  printf("Available commands:\n\topen <acc_num>\n\twithdraw <amount>\n\tdeposit <amount>\n\tbalance\n\tquit\n\n");

  // While the line buffer does not match quit command
  while (strcmp(buffer, "quit"))
  {
    // Reset buffer
    bzero(buffer, MAX_BUF);

    // Request client input

    printf("Client: ");
    if (fgets(buffer, MAX_BUF, stdin) == NULL)
    {
      perror("client input");
      exit(1);
    }
    // Remove the trailing newline character
    buffer[strcspn(buffer, "\n")] = '\0';

    // Write to sever
    write(sock, buffer, MAX_BUF);

    // Get response
    read(sock, buffer, MAX_BUF);

    // Print response
    printf("Server: %s\n", buffer);
  }

  return 0;
}

