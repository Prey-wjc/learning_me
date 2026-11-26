#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include<fcntl.h>
#include<errno.h>
#include<sys/socket.h>
#include<string.h>
#include<signal.h>
#include<sys/wait.h>
#include<pthread.h>

#define _SERVER_IP_ "127.0.0.1"
#define _SERVER_PORT_ 8080
#define _BACKLOG_ 128
int net_init(char*ip,int port){
	int server_sock;
	if((server_sock=socket(AF_INET,SOCK_STREAM,0))==-1){
		perror("net_inet socket call failed");
		return -1;
	}
	struct sockaddr_in server_addr;
	bzero(&server_addr,sizeof(server_addr));
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(port);
	if(!ip){
		server_addr.sin_addr.s_addr=INADDR_ANY;
	}else{
		inet_pton(AF_INET,ip,&server_addr.sin_addr.s_addr);
	}
	if((bind(server_sock,(struct sockaddr*)&server_addr,sizeof(server_addr)))==-1){
		perror("net_init bind call failed");
		return -1;
	}
	listen(server_sock,_BACKLOG_);
	return server_sock;
}
int first_response(int sock,char*cip){
	char response[1024];
	bzero(response,sizeof(response));
	sprintf(response,"Hi,[%s] connect server success.\n",cip);
	send(sock,response,strlen(response),0);
	return 0;
}
