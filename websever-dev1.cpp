#include<iostream>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<string.h>
#include<arpa/inet.h>
#include<error.h>
#include"webserver-dev1.h"
#include"IO-threadpool.h"

int main(int argc,char*argv[])//写入端口与资源根目录
{
	std::cout << "project start " << std::endl;
	if (argc < 3)
	{
		std::cout << "Please enter in the format: Port: Resource Root Directory:"<<std::endl;
		exit(-1);
	}
	else if(argc==3)
	{
		chdir(argv[2]);//设置资源根目录
		unsigned int port = atoi(argv[1]);
		std::cout << "Server start success" << std::endl;
		if ((epollrun(port)) == -1)
		{
			std::cout << "creating epoll fail " << std::endl;
			exit(-1);
		}
		return 0;
	}

}