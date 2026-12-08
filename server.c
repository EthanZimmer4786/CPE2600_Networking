/**********************************************
*  Filename: server.c
*  Description: Basic TCP comms
*  Author: Ethan Zimmer
*  Date: 12/3/2026
*  Compile: gcc -o server server.c bank_manager.c
***********************************************/  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "bank_manager.h"


#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 1234
#define MAX_BUF 128

static char buffer[MAX_BUF];
static int ret;
static int client_acc_num;

static int get_server_socket(char* ip, const int port)
{
  // Create socket
  const int ssock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (ssock < 0)
  {
    perror("socket");
    exit(1);
  }

  // Create socket address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(port),
    .sin_addr.s_addr = htonl(INADDR_ANY)
  };

  // Bind socket
  ret = bind(ssock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (ret < 0)
  {
    perror("bind");
    exit(1);
  }

  // Start listening
  if (listen(ssock, 5) != 0)
  {
    perror("listen");
    exit(1);
  }

  printf("Server connection: %s:%d\n", ip, port);

  // Return socket file descriptor
  return ssock;
}


static int log_command()
{
  // Print command
  printf("%d: %s\n", client_acc_num, buffer);
  sleep(0);

  // Save to file
  FILE* f = fopen("log.log", "a");
  if (f != NULL)
  {
    fprintf(f, "%d: %s\n", client_acc_num, buffer);
    fclose(f);
    return 0;
  }
  printf("Failed to save log to file.\n");
  return 1;
}


static int parse_buffer()
{
  log_command();

  char* token = strtok(buffer, " ");

  // Open

  if (!strcmp(token, "open"))
  {
    token = strtok(NULL, " ");
    const int acc_num = atoi(token);

    if (query_account(acc_num) == 0)
    {
      sprintf(buffer, "Bank account found");
    }
    else
    {
      if (add_account(acc_num) == 0)
      {
        sprintf(buffer, "Bank account created");
      }
      else
      {
        sprintf(buffer, "Failed to create account");
        return 1;
      }
    }
    // Update client account number
    client_acc_num = acc_num;
  }

  // Balance

  else if (!strcmp(token, "balance"))
  {
    float bal;
    balance(client_acc_num, &bal);

    sprintf(buffer, "Current Balance: %.2f", bal);
  }

  // Deposit

  else if (!strcmp(token, "deposit"))
  {
    float bal;

    token = strtok(NULL, " ");
    const float amount = atof(token);

    deposit(client_acc_num, amount, &bal);

    sprintf(buffer, "Deposited: %.2f. New Balance: %.2f", amount, bal);
  }

  // Withdraw

  else if (!strcmp(token, "withdraw"))
  {
    float bal;

    token = strtok(NULL, " ");
    const float amount = atof(token);

    if (withdraw(client_acc_num, amount, &bal) != 0)
    {
      sprintf(buffer, "Withdrawal failed. Current Balance: %0.2f", bal);
    }
    else
    {
      sprintf(buffer, "Withdrew: %0.2f. Current Balance: %0.2f", amount, bal);
    }
  }

  // Quit

  if (!strcmp(token, "quit"))
  {
    save_accounts();

    exit(0);
  }

  return 0;

}


int main (void)
{
  // Initialize accounts
  if (init_accounts() != 0)
  {
    perror("init accounts");
    exit(1);
  }

  // Initialize server socket
  const int ssock = get_server_socket(SERVER_IP, SERVER_PORT);
  printf("Server socket initialized\n");

  while (1)
  {
    struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);

    printf("Server ready for connection\n");

    // Accept connection from client
    const int csock = accept(ssock, (struct sockaddr *) &client_addr, &len);
    if (csock < 0)
    {
      perror("accept");
      continue;
    }

    // Print client info
    printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    bool disconnect = false;
    while(!disconnect)
    {
      // Get info from client
      ret = recvfrom(csock, buffer, MAX_BUF, 0, NULL, NULL);
      if (ret <= 0)
      {
        perror("client get");
        close(csock);
        break;
      }

      if (parse_buffer() != 0)
      {
        perror("parse");
        disconnect = true;
      }

      // Send info to client
      ret = sendto(csock, buffer, MAX_BUF, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
      if (ret < 0)
      {
        perror("client send");
        close(csock);
        break;
      }
    }
  }
  return 0;
}