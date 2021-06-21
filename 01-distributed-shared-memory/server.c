/*
Project 1 - Server-Client Shared memory
Mohammad Ghabin 1161318
Malak Ibrahim
Ayman Salman

Attached the code of server and client ,

The idea of our code was , the client connect to server then send the option which the client want and the key of memory like CREATE 2 , LOCK 2 ... etc  , of course the client should create the memory first if the client doesn't created the memory first other options can't happen ..
the options are

Note : The server support multiple clients simultaneously usind threads

-CREATE id
if the memory was exist , the client will be added to it's clients list else the memory will be created first then the client will be added to it's clients list
Note : the shared memories in the server are representing in linked list of structure memory

so any new memory created will added to this list .

-LOCK id
this option can happen if adding the client to the list of the memory with id is done

we used mutex for each memory which is in the structure of the memory to lock it and prevent any other client to lock it until the first client unlocked it

if the creation not happen before lock, the server will send feedback that tell the client that the option if failed and the cause .

-READ/WRITE id

this option can happen if creation of the memory and locking the memory is done

if any one of the above not happen , the server will send feedback that tell the client that the option if failed and the cause .

-UNLOCK id
this option can happen if attaching the memory and locking it by the same client is done
if any one of the above not happen , the server will send feedback that tell the client that the option if failed and the cause .

-DELETE id
this option can happen if attaching the memory is done and the memory is not locked by the same client
in this option the client will be removed from the list of clients in this memory
and if the client was the last one , the memory will be deleted .
the client can close the connection after typing Quit

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/sem.h>
#include <unistd.h>

#define PORT 7000 //port of the server
#define memSize 1024 // size of each memory
#define numOfClients 10 //number of clients can join a memory


struct memoryNode
{
    int id;   // id of the memory
    char storage[memSize]; // size of the memory
    int listOfClients[numOfClients]; // list of clients ids are using the memory
    int clientsNumIn; // number of clients using the memory
    int lockedBy;     // this attribute is for save the clifd of the client who locked it at these time
    pthread_mutex_t lock; // mutex to give the permission for a just client at a time for read and write and other clients who want to read the same memory will wait
    struct memoryNode *next; // pointer to the next node of memories list
};
typedef struct memoryNode ptr;

ptr *head = NULL;
ptr *last = NULL;


void * socketThread(void *); // function to manage each client connected to the server usng threads

void main()
{
    // declare variables & structures needed
    int sockfd; // socket descriptor, an integer (like a file-handle)
    struct sockaddr_in serverAddr;
    int newSocket;
    struct sockaddr_in newAddr;
    //struct sockaddr_storage serverStorage;
    //socklen_t size;
    socklen_t addr_size;
    //char buffer[1024];

//creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0); // AF_INET (IPv4 protocol), SOCK_STREAM: TCP(reliable, connection oriented), Protocol value for Internet Protocol(IP), which is 0.
    printf("[*]Server Socket Created Sucessfully.\n");
    memset(&serverAddr, '\0', sizeof(serverAddr)); // to fill a block of memory with a particular value ('\0')

    serverAddr.sin_family = AF_INET; // AF_INET (IPv4 protocol)
    serverAddr.sin_port = htons(PORT); // port number
    serverAddr.sin_addr.s_addr = INADDR_ANY; // INADDR_ANY binds the socket to all available interfaces
// binding the socket
    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    printf("[*]Bind to Port number %d.\n", PORT);
// listning for requests of connections
    listen(sockfd, 5); // 5 is the maximum length to which the queue of pending connections for sockfd may grow
    printf("[*]Listening...\n");
//creating array of thread which give each client a thread to deal with them simultaneously
    pthread_t tid[50];

    while(1)
    {
// accepting connection requests from clients
        int i = 0;
        newSocket = accept(sockfd, (struct sockaddr*)&newAddr, &addr_size);
        printf("\n[*]client with ID=%d is connected\n",newSocket);
        // create a thread for each client
        if( pthread_create(&tid[i], NULL, socketThread, &newSocket) != 0 )
            printf("Failed to create thread\n");
        if( i >= 5)
        {
            i = 0;
            while(i < 5)
            {
                pthread_join(tid[i++],NULL);
            }
            i = 0;
        }
    }

}

// this is the function used to deal ith each client and it's  messages which take the clientfd as attribute
void * socketThread(void *fd)
{
    int key ; //key of memory
    ptr *currentNode = NULL ; // this is pointer to the memory we are using at the moment:)
    int clifd= *((int*)fd); //casting the clifd to integer

    char cli_message2[1024];
    char buff[1024];

    // receive the messages from client and do the appropriate job for it
    while(read(clifd,cli_message2,sizeof(cli_message2) ) > 0)
    {
        char *message = malloc(sizeof(cli_message2)+200);
        printf("\n********%s*********\n",cli_message2);
        strcpy(message,"Hello Client : You send option ");
        strcat(message,cli_message2);
        strcpy(buff,message);
        free(message);
        sleep(1);
        write(clifd,buff,sizeof(buff));


        char *array[2];

        array[0] = strtok (cli_message2, " ");
        /* get the first token */

        array[1] = strtok(NULL, " ");

        /* get the key which is in the second token*/


        key = atoi(array[1]);
        printf("\nThe key of memory in the message option = %d\n",key);

        /*
        // CREATE
        -- CREATE is needed when the client want to create a new memory or join an exist one
         so on this section we should check if the memory allocated before or should allocate first
         *if the result was ( memory is allocated before ) we check if the client is already in it's list
         of clients who using it , if the memory is allocated and the client not on it's list , the client will be added to it's list
         *if the memory is not exist ,the memory will be created and the client will be added to it's list

        */
        if(strcmp(array[0],"CREATE")==0)
        {

            printf("\nin section Create");

            // we should search in the list of memories if the memory needed is exist or not
            ptr *searchNode = head; //  we start from first node of the list which is head

            int flag = 0; // flag will have value 1 if the memory is exist and the client not in it's list of clients
            // and 0 if not exist
            while(searchNode!=NULL)
            {
                int flagForExitWhile =0 ; // this flag will have value 1 if the client is in the memory
                if(searchNode->id ==key)
                {
                    // if the memory which requested is found we search to check if the client is already in the list of the memory clients
                    int i = 0;
                    for(i=0 ; i<numOfClients ; i++)
                    {
                        if(searchNode->listOfClients[i]==clifd)
                        {
                            printf("\nMemory %d is already attached to the client %d\n",searchNode->id,clifd);
                            flag = 1;
                            currentNode = searchNode;
                            flagForExitWhile =1; // this flag is for exit while loop if the
                            break;
                        }
                    }
                    if(flagForExitWhile ==1)
                        break; // the whil loop will exit if the client is already inthe memory

                    // if the client is new to the memory we sould add it to any empty index ( empty index has a value -1 )
                    for(i=0 ; i<numOfClients ; i++)
                    {
                        if(searchNode->listOfClients[i]== -1) // if there an empty place ( with -1 value) the client id will save in it
                        {
                            searchNode->listOfClients[i]=clifd;
                            searchNode->clientsNumIn ++ ; // increasing the number of clients who using the memory
                            flag = 1; // make the flag 1
                            currentNode =searchNode;
                            break;
                        }
                    }
                    break;
                }
                else
                    searchNode = searchNode->next;
            }
// if the memory dosen't exist we should create a new one and add the client to it
            if(flag==0)
            {
                printf("\nMemory not found\n");
                ptr *temp_node;
                temp_node = (ptr *) malloc(sizeof(ptr));
                temp_node->id=key;
                temp_node->clientsNumIn=0;
                int i = 0;
                // here we initialized all values of the array to -1 which means that no client on it untill now
                // and the empty position have the value -1
                for(i=0 ; i<numOfClients; i++)
                {
                    temp_node->listOfClients[i]=-1;
                }

                temp_node->listOfClients[0]=clifd; // 0 because it's the first client using it :)
                temp_node->clientsNumIn ++ ; // increase number of clientusing the list by 1
                pthread_mutex_init(&temp_node->lock,NULL); // the mutex of the memory is initialized
                temp_node->next=NULL;
                //For the 1st element
                if(head==NULL)
                {
                    head=temp_node;
                    last=temp_node;
                }
                else
                {
                    last->next=temp_node;
                    last=temp_node;
                }
                currentNode= temp_node ;

            }


// following is to give feedback to the client about the CREATE process
            char *message = malloc(sizeof(cli_message2)+200);
            strcpy(message,"Hello Client : ");
            char snumm[10];
            sprintf(snumm,"%d",currentNode->id);
            strcat(message,snumm);
            strcat(message," your memory is attached and you are the client number ");
            char snum[10];
            sprintf(snum,"%d",currentNode->clientsNumIn);
            strcat(message, snum);
            strcat(message," with client id ");
            sprintf(snum,"%d",clifd);
            strcat(message,snum);
            strcat(message,"\n");
            strcpy(buff,message);
            free(message);
            //printf("\ndone");

            sleep(1);
            write(clifd,buff,sizeof(buff));

            continue; // continue if the option was CREATE and receive the other  message (option)
        }

//////////////////////////////////////////////////////////////////////////////////////////////////

        /*
        --LOCK
         is needed when the client want to read or write on the memory
        in this section we should check if the memory that the client request to lock it's exist and he created it by showing
        if the client in it's list and check if it's not locked by the same client
          */
        if(strcmp(array[0],"LOCK")==0  )
        {
            int isCreated=0,isLocked=0; // these flags used to save the result on them

            ptr *searchNode = head;
            int flag = 0;
            while(searchNode!=NULL)
            {
                if(searchNode->id ==key)
                {
                    currentNode=searchNode;
                    flag=1;
                }
                searchNode = searchNode->next;
            }
            if(flag==1)
            {
                //we check if the client is on it's clients list and if yes we set flag isCreated to one
                int i =0 ;
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        isCreated=1;
                        printf("The client is in the memory list of clients\n");
                    }
                }
                /*check if the client is already locked it because the client should not locked it another
                  time if he lock it at the moment*/
                if(currentNode->lockedBy==clifd)
                {
                    isLocked=1;
                    printf("The memory is already locked by the client\n");

                }
            }
            /*if the client is on the memory list and not locked it at the same time he/she can lock it */
            if( isCreated && !isLocked )
            {
                printf("\nin section LOCK");
                pthread_mutex_lock(&currentNode->lock); // mutex is locked to prevent another client to lock it and wait
                printf("\nMemory is locked");
                isLocked = 1;

                printf("\nisLocked changed to 1");

                // send feedback to the client to say that the memory is locked
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"Memory is Locked");
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                currentNode->lockedBy = clifd; // set lockedBy to the client id which is used to prevent the same client lock it another time at the moment
                continue;
            }
            else
            {
                char *message = malloc(sizeof(cli_message2)+200);
                // these feedback if the client is not in the memory list or if he locked it now
                strcpy(message,"failed ->");
                if(!isCreated)
                {
                    printf("failed -> The memory should be created by the client before\n");
                    strcat(message," *The memory should be created by the client before\n");
                }
                if(isLocked)
                {
                    printf("failed -> The memory should not be locked by the same client\n ");
                    strcat(message," *The memory should not be locked by the same client\n");
                }

                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                continue;
            }

        }
        /*
        //READ / WRITE
        // should be after doing the lock in the memory
        first we should check if the client is in the memory list( created )
        and we should check if the client has been locked it before doing the process of read or write
        */
        if(strcmp(cli_message2,"READ")==0  )
        {
            int isCreated=0,isLocked=0;

            ptr *searchNode = head;
            int flag = 0;
            // while loop to find the memory if it exist
            while(searchNode!=NULL)
            {
                if(searchNode->id ==key)
                {
                    currentNode=searchNode;
                    flag=1;
                }
                searchNode = searchNode->next;
            }
            if(flag==1)
            {
                //we check if the client is on it's clients list and if yes we set flag isCreated to one
                int i =0 ;
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        isCreated=1;
                        printf("The client is in the memory list of clients\n");
                    }
                }
                /*check if the client is already locked it*/
                if(currentNode->lockedBy==clifd)
                {
                    isLocked=1;
                    printf("The memory is already locked by the client\n");

                }
            }
// if the client is in its list and locked it , the client can READ it's content
            if( isCreated && isLocked)
            {

//send the content of the memory
                char *message = malloc(sizeof(cli_message2)+200);
                printf("\nin section READ");
                strcpy(message,"Content of memory is :  ");
                strcat(message,currentNode->storage);
                strcpy(buff,message);

                sleep(1);
                write(clifd,buff,sizeof(buff));
// feedback for the success
                strcpy(message,"Content reading is done ");
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                continue;
            }

            else
            {
// feedback for failure ( when the client is not on the list of the memory or it's not created or it's not locked )
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"failed ->");
                if(!isCreated)
                {
                    printf("failed -> The memory should be created by the client before\n");
                    strcat(message," *The memory should be created by the client before\n");

                }
                if(!isLocked)
                {
                    printf("failed -> The memory should be locked by the client\n");
                    strcat(message," *The memory should be locked by the client\n");
                }
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                strcpy(buff,"");
                write(clifd,buff,sizeof(buff));
                continue;

            }
        }
        // these section is same of READ
        if(strcmp(cli_message2,"WRITE")==0)
        {
            int isCreated=0,isLocked=0;

            ptr *searchNode = head;
            int flag = 0;
            // while loop to find the memory if it exist
            while(searchNode!=NULL)
            {
                if(searchNode->id ==key)
                {
                    currentNode=searchNode;
                    flag=1;
                }
                searchNode = searchNode->next;
            }
            if(flag==1)
            {

                int i =0 ;
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        isCreated=1;
                        printf("The client is in the memory list\n");
                    }
                }
                if(currentNode->lockedBy==clifd)
                {
                    isLocked=1;
                    printf("The memory is alread locked by the client\n");
                }
            }

            if(isCreated && isLocked )
            {
                printf("\nin section WRITE");
                strcpy(buff,"1 Send The content you want to save");
                write(clifd,buff,sizeof(buff));
                read(clifd,cli_message2,sizeof(cli_message2));
                strcpy(currentNode->storage, cli_message2);
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"Content is saved ");
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));


                continue;
            }
            else
            {
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"failed ->");
                if(!isCreated)
                {
                    printf("failed -> The memory should be created by the client before\n");
                    strcat(message," *The memory should be created by the client before\n");

                }
                if(!isLocked)
                {
                    printf("failed -> The memory should be locked by the client\n");
                    strcat(message," *The memory should be locked by the client\n");
                }


                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                strcpy(buff,"");
                sleep(1);
                write(clifd,buff,sizeof(buff));

                continue;
            }
        }


//UNLOCK
        /*
        // this option is needed after finishing the read/write process to give another client chance
                to lock the memory and use it
            this option will not happen if the memory is not created (attached to the client) or locked by the client
        */
        if(strcmp(cli_message2,"UNLOCK")==0)
        {
            int isCreated=0,isLocked=0;

            ptr *searchNode = head;
            int flag = 0;
            while(searchNode!=NULL)
            {
                // while loop to find the memory if it exist
                if(searchNode->id ==key)
                {
                    currentNode=searchNode;
                    flag=1;
                }
                searchNode = searchNode->next;
            }
            //if it found then we check if the client is in its list or not ( to make sure that the client send CREATE before)
            if(flag==1)
            {
                //we check if the client is on it's clients list and if yes we set flag isCreated to one
                int i =0 ;
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        isCreated=1;
                        printf("The client is in the memory list of clients\n");
                    }
                }
                /*check if the client is already locked it */
                if(currentNode->lockedBy==clifd)
                {
                    isLocked=1;
                    printf("The memory is already locked by the client\n");

                }
            }
// if the client is in its list and locked it , the client can UNLOCK the memory
            if(isCreated && isLocked)
            {

                printf("\nin section UNLOCK");
                // here the memory is unlocked by unlocking the mutex of the memory
                pthread_mutex_unlock(&currentNode->lock);
                currentNode->lockedBy=-1;
                printf("Memory is unlocked");
                isLocked = 0;
                printf("\nisLocked changed to %d",isLocked);
// feedback for the success
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"Memory is unlocked");
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                continue;
            }
            else
            {
                //feedback for failure when the memory is not locked by the client or the client is not in its list of clients
                printf("failed -> The memory should be created and locked ( one or both of them is not done)");
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"failed ->");
                if(!isCreated)
                {
                    printf("failed -> The memory should be created by the client before\n");
                    strcat(message," *The memory should be created by the client before\n");

                }
                if(!isLocked)
                {
                    printf("failed -> The memory should be locked by the client\n");
                    strcat(message," *The memory should be locked by the client\n");
                }
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                continue;
            }
        }

        /*
        //REMOVE
          to remove the client from the list of the clients in the memory and if the number of clients became 0 the memory should be removed
         this option it accepted when the memory is created and unlocked
        */
        if(strcmp(cli_message2,"DELETE")==0 )
        {

            int isCreated=0,isLocked=0;

            ptr *searchNode = head;
            int flag = 0;
            // while loop to find the memory if it exist
            while(searchNode!=NULL)
            {
                if(searchNode->id ==key)
                {
                    currentNode=searchNode;
                    flag=1;
                }
                searchNode = searchNode->next;
            }
            //if it found then we check if the client is in its list or not ( to make sure that the client send CREATE before)
            if(flag==1)
            {
                //we check if the client is on it's clients list and if yes we set flag isCreated to one
                int i =0 ;
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        isCreated=1;
                        printf("The client is in the memory list of clients\n");
                    }
                }
                /*check if the client is already locked it*/
                if(currentNode->lockedBy==clifd)
                {
                    isLocked=1;
                    printf("The memory is already locked by the client\n");

                }
            }
            // if the client is in its list and unlocked it , the client can DELETE ( unattached) the memory
            if( isCreated && !isLocked )
            {


                printf("\nin section DELETE");


                int i =0,j=0;
                /* in this loop the server search to find he client id in the list of clients of the memory and remove
                     it by making it's position to -1 then shift clients which are after it */
                for(i=0; i<numOfClients ; i++)
                {
                    if(currentNode->listOfClients[i]==clifd)
                    {
                        currentNode->listOfClients[i]=-1; // give the index of the client id a value of -1 which mean it's deleted
                        // shifitng the other clients to make sure hat the list of the clients is arranged well
                        for(j=i; j<numOfClients-1; j++)
                        {
                            currentNode->listOfClients[j]=currentNode->listOfClients[j+1];
                        }
                        currentNode->listOfClients[j]=-1;
                    }
                }
                currentNode->clientsNumIn -=1;
                printf("\nThe client %d is deleted from memory list \n",clifd);
                // if the client was the last one who unattached from the memory it should be removed from the list of memories
                if( currentNode->clientsNumIn  == 0)
                {

                    ptr *myNode = head, *previous=NULL;
                    int flag = 0;

                    while(myNode!=NULL)
                    {
                        if(myNode->id==key)
                        {

                            if(previous==NULL)
                                head = myNode->next;
                            else
                                previous->next = myNode->next;

                            printf("\nthe memory is deleted\n");


                            flag = 1;
                            free(myNode); //need to free up the memory to prevent memory leak
                            break;
                        }

                        previous = myNode;
                        myNode = myNode->next;
                    }



                }
                if(flag==0)
                    printf("Key not found!\n");
                char *message = malloc(sizeof(cli_message2)+200);
                // feedback that the client is unattached
                strcpy(message,"you are deleted from list ");
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
                continue;
            }
            //feedback for failure when the memory is locked by the client or the client is not in it's list of clients
            else
            {
                char *message = malloc(sizeof(cli_message2)+200);
                strcpy(message,"failed ->");
                if(!isCreated)
                {
                    printf("failed -> The memory should be created by the client before\n");
                    strcat(message," *The memory should be created by the client before\n");

                }
                if(isLocked)
                {
                    printf("failed -> The memory should not locked by the client");
                    strcat(message," *The memory should not locked by the client\n");
                }
                strcpy(buff,message);
                free(message);
                sleep(1);
                write(clifd,buff,sizeof(buff));
            }
        }

    }

}
