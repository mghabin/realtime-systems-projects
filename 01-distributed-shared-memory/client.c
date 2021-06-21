/*
Project 1 - Server-Client Shared memory
Mohammad Ghabin 1161318
Malak Ibrahim
Ayman Salman
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 7000

void main()
{

    char message[1000];
    char buffer[1024];
    strcpy(message,"");

    int clientSocket;
    struct sockaddr_in serverAddr;

// creating the socked
    clientSocket = socket(PF_INET, SOCK_STREAM, 0);
    printf("[+]Client Socket Created Sucessfully.\n");
//initializing valuesof socket
    memset(&serverAddr, '\0', sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
// connecting the client to the server
    if( connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr))==0)
        printf("[+]Connected to Server.\n");
    else{
    printf("[+]Connecting to Server is failed.\n");
    //return 0;
    }


//this loop is reading the options and sent them to the server and will stop and close the connection
// when the user enter Quit

    while(strcmp(message,"Quit")!=0)
    {
        printf("\n\nMain Menu\n");
        printf(" CREATE\n");
        printf(" LOCK\n");
        printf(" READ\n");
        printf(" WRITE\n");
        printf(" UNLOCK\n");
        printf(" DELETE\n");
        printf(" Quit(to close connection)\n");
        printf(" Please enter an option from the main menu with memory ID: ");
        gets(&message);
        if(strcmp(message,"Quit")==0)
            continue;
        sleep(1);
        // send the option to the server
        if( write(clientSocket, message, sizeof(message)) < 0)
        {
            printf("Send option CREATE failed\n");
        }
        else printf("Send option done\n");

        //receive feedback of sending the option ( to make sure that the option is arrived to the server
        if(read(clientSocket, buffer, sizeof(buffer)) < 0)
        {
            printf("Receive failed\n");
        }
        printf("Data received: %s\n",buffer);

        // if the option is WRITE we need to send the text we want to save it in the memory
        if(strncmp(message,"WRITE",5)==0)
        {
            if(read(clientSocket, buffer,sizeof(buffer))>0)
                //Print the received message
                printf("Data received: %s\n",buffer);
            if(strncmp(buffer,"1",1)==0)
            {
                printf("\n Enter the content you want to save : ");
                gets(&message);
                sleep(1);
                if( write(clientSocket, message,sizeof(message))< 0)
                {
                    printf("Send the content is failed\n");
                }
                else printf("Send the content is done\n");
            }
        }

        // if the option is READ we need to receive the content of the memory
        if(strncmp(message,"READ",4)==0)
        {
            if(read(clientSocket, buffer,sizeof(buffer)) < 0)
            {
                printf("Receive failed\n");
            }
            //Print the received message
            printf("Data received: %s\n",buffer);
        }

        //feedback of the process we requested
        if(read(clientSocket, buffer,sizeof(buffer)) < 0)
        {
            printf("Receive failed\n");
        }
        //Print the received message
        printf("Data received: %s\n",buffer);


    }
// closing the connection with server if the user entered "Quit"
    close(clientSocket);
}