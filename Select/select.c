#include"server.h"
int main()
{
	int readyNum;
	int index=0;
	int client_sock;
	struct sockaddr_in client_addr;
	socklen_t addrlen=sizeof(client_addr);
	fd_set set,oset;
	FD_ZERO(&set);
	FD_ZERO(&oset);
	char buf[1024];
	size_t rdsize;
	int server_sock=net_init(_SERVER_IP_,_SERVER_PORT_);
	int client_io_arr[1024];
	char*msg="socket call success\n";
	if(server_sock==-1){
		perror("secket call failed");
		exit(0);
	}
	int maxfd=server_sock;
	FD_SET(server_sock,&set);
	while(1){
		bzero(&buf,sizeof(buf));
		oset=set;
		addrlen=sizeof(client_addr);
		if((readyNum=select(maxfd+1,&oset,NULL,NULL,NULL))==-1){
			perror("select call failed");
			exit(0);
		}
		if(FD_ISSET(server_sock,&oset)){
			if((client_sock=accept(server_sock,(struct sockaddr*)&client_addr,&addrlen))==-1){
				perror("accept call failed");
				exit(0);
			}else{
				FD_SET(client_sock,&set);
				client_io_arr[index++]=client_sock;
				char cip[16];
				bzero(cip,sizeof(cip));
				inet_ntop(AF_INET,&client_addr.sin_addr,cip,sizeof(cip));
				first_response(client_sock,cip);
			}
		}
		for(int i=0;i<index;i++){
			if(FD_ISSET(client_io_arr[i],&oset)){
				if((rdsize=(recv(client_io_arr[i],(void *)buf,sizeof(buf),MSG_NOSIGNAL)))==-1){
					perror("recv call failed");
					close(client_io_arr[i]);
					FD_CLR(client_io_arr[i],&set);
					client_io_arr[i]=client_io_arr[--index];
					i--;
					continue;
				}else if(rdsize==0){
					printf("client %d exit...\n",client_io_arr[i]);
					close(client_io_arr[i]);
					FD_CLR(client_io_arr[i],&set);
					client_io_arr[i]=client_io_arr[--index];
					i--;
					continue;
				}
				//send(client_io_arr[i],msg,strlen(msg),MSG_NOSIGNAL);
				printf("client_sock %d send msg:%s\n",client_io_arr[i],buf);
			}	
		}
		maxfd=server_sock;
		for(int i=0;i<index;i++){
			if(client_io_arr[i]>maxfd)maxfd=client_io_arr[i];
		}
	}
}
