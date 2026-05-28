//#include<iostream>
//#include<unistd.h>
//#include<stdio.h>
//#include<stdlib.h>
//#include<sys/socket.h>
//#include<sys/epoll.h>
//#include<netinet/in.h>
//#include<string.h>
//#include<arpa/inet.h>
//#include<error.h>
//#include<errno.h>
//#include<fcntl.h>
//#include<string.h>
//#include <sys/stat.h>
//#include <dirent.h>
//#include <cctype> 
//#include"webserver-dev1.h"
//#include <string.h>
//#include <stdio.h>
//
//
////通过文件得到content-type响应头的值
//// 根据文件名返回 HTTP Content-Type
//const char* get_content_type(const char* filename)
//{
//	// 获取最后一个 . （取后缀）
//	const char* ext = strrchr(filename, '.');
//
//	if (!ext) return "text/plain";  // 无后缀默认文本
//
//	// HTML
//	if (strcmp(ext, ".html") == 0 || strcmp(ext, ".htm") == 0)
//		return "text/html";
//
//	// 纯文本
//	if (strcmp(ext, ".txt") == 0 || strcmp(ext, ".c") == 0 || strcmp(ext, ".h") == 0)
//		return "text/plain";
//
//	// CSS
//	if (strcmp(ext, ".css") == 0)
//		return "text/css";
//
//	// JS
//	if (strcmp(ext, ".js") == 0)
//		return "application/javascript";
//
//	// 图片
//	if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".jpeg") == 0)
//		return "image/jpeg";
//
//	if (strcmp(ext, ".png") == 0)
//		return "image/png";
//
//	if (strcmp(ext, ".gif") == 0)
//		return "image/gif";
//
//	if (strcmp(ext, ".ico") == 0)
//		return "image/x-icon";
//
//	// JSON
//	if (strcmp(ext, ".json") == 0)
//		return "application/json";
//
//	// 视频
//	if (strcmp(ext, ".mp4") == 0)
//		return "video/mp4";
//
//	// 音频
//	if (strcmp(ext, ".mp3") == 0)
//		return "audio/mpeg";
//
//	// 默认
//	return "application/octet-stream";
//}
//
//int hexit(char c)
//{
//	if (c >= '0' && c <= '9')
//	{
//		return c-'0';
//	}
//	else if (c >= 'a' && c <= 'f')
//	{
//		return c - 'a' + 10;
//	}
//	else if (c >= 'A' && c <= 'F')
//	{
//		return c - 'A' + 10;
//	}
//	return -1;
//}
//
////收到访问中文资源的请求时，对URL编码的路径进行解码
//int decodMsg(char* path_out, char* path_in)
//{
//	bool flag=false;
//	for (; *path_in != '\0'; ++path_out, ++path_in)
//	{
//		if (flag)
//		{
//			if (path_in[2]=='\0')
//				{
//					flag = true;
//				}
//			if (*path_in == '%' && isdigit(path_in[1]) && isdigit(path_in[2]))
//			{
//				*path_out = hexit(path_in[1]) + hexit(path_in[2]);
//				path_in += 2;
//			}
//			else
//			{
//				*path_out = *path_in;
//			}
//		}
//		else 
//		{
//			*path_out = *path_in;
//		}
//
//	}
//	return 0;
//}
//
//
//
//
////发送文件数据块
//int sendFile(int cfd, char* file)
//{
//	char buf[4096];
//	int fd = open(file, O_RDONLY);
//	if (fd == -1)
//	{
//		perror("open error");
//		return -1;
//	}
//	int len;
//	while (len=read(fd,buf,sizeof(buf))>0)
//	{
//		int ret = send(cfd,buf,len,0);
//		if (ret == -1)
//		{
//			perror("send error");
//				close(fd);
//				return -1;
//		}
//	}
//	if (len == -1)
//	{
//		perror("read error");
//		return -1;
//	}
//	return 0;
//}
//
//
////发送目录数据块
//int sendDir(int cfd, char* file)
//{
//	char buf[4096];
//	struct dirent** list = nullptr;
//	int num=scandir(file,&list,NULL,alphasort);
//	if (num == -1)
//	{
//		perror("scandir error");
//		return -1;
//	}
//	char path[1024];struct stat st;
//	sprintf(buf, "<html><head><title>%s</title></head><body><table>", file);
//	for (int i = 0; i < num; i++)
//	{
//		sprintf(path, "%s%s", file, list[i]->d_name);//得到资源目录下的每个文件/文件夹的完整路径
//		int ret = stat(path,&st);
//		if (ret == -1)
//		{
//			perror("stat error");
//			continue;
//		}
//		if (S_ISDIR(st.st_mode))//是目录
//		{
//			sprintf(buf + strlen(buf), "<tr><td><a href=\"%s/\">%s</a></td><td>%ld</td></tr>",list[i]->d_name, list[i]->d_name,(long)st.st_size);
//			free(list[i]);
//		}
//		else//是文件
//		{
//			sprintf(buf + strlen(buf), "<tr><td>%s</td><td>%ld</td></tr>",list[i]->d_name,st.st_size);
//			free(list[i]);
//		}
//		send(cfd,buf,strlen(buf),0);
//		memset(path,0,strlen(path));
//		memset(buf,0,strlen(buf));
//	}
//	sprintf(buf,"</body></table></html>");
//	send(cfd, buf, strlen(buf), 0);
//	free(list);
//	return 0;
//}
//
////发送响应除数据块的所有数据
//int sendHead(int cfd, int status, char* file,const char*state,size_t length)
//{
//	printf("entr sendHead");
//	char buf[1024];
//	sprintf(buf,"HTTP/1.1 %d %s\r\n",status,state);
//	sprintf(buf+strlen(buf), "content-type: %s\r\ncontnet-length: %ld", get_content_type(file), length);
//	strcat(buf,"\r\n\r\n");
//	int ret=send(cfd,buf,strlen(buf),0);
//	if (ret==-1)
//	{
//		perror("send error");
//		return -1;
//	}
//	return 0;
//}
//
//
////这里的fd是监听套接字
//int acceptconn(int fd,int epfd,struct epoll_event*evs)
//{
//	std::cout << "enter accepconn " << std::endl;
//	int afd = accept(fd,NULL,NULL);
//		if (afd == -1)
//		{
//			perror("accept error");
//			return -1;
//		}
//		std::cout << "get listen fd" << std::endl;
//		int flag=fcntl(afd,F_GETFL,flag);
//		flag |= O_NONBLOCK;
//		int ret = fcntl(afd,F_SETFL);
//		if (ret < 0)
//		{
//			perror("fcntl error");
//			close(afd);
//			return -1;
//		}
//		evs->data.fd = afd;
//		evs->events = EPOLLIN | EPOLLET;
//		 ret=epoll_ctl(epfd,EPOLL_CTL_ADD,afd,evs);
//		if (ret == -1)
//		{
//			perror("epoll_ctl error");
//			close(afd);
//			return -1;
//		}
//		return afd;
//}
//
////默认http协议，解析接收的请求行数据，并响应客户端请求
//int recvhttprequest(int cfd, char* buff, size_t length)
//{
//	char method[6];//请求行的提交数据方式GET/POST
//	char path[2048];//请求行的资源路径
//	char way[24];//协议名称
//	sscanf(buff,"%[^ ] %[^ ] %[^ ]",method,path,way);
//	if (strcasecmp(method, "GET") != 0)//不区分大小写比较字符串
//	{
//		std::cout << "User request is too large, read data outside the request line，Or the request method is not GET" << std::endl;
//		return -1;
//	}
//	char* file = nullptr;
//	decodMsg(path,path);//把url编码的路径解码
//	if (strcmp(path, "/") == 0)//用户访问的是资源根目录
//	{
//	}
//	else//用户访问的是资源根目录下的某个资源
//	{
//		file = path + 1;//去掉资源路径前的/，使用相对路径访问
//	}
//	struct stat st;
//	for (int i = 0; i < strlen(path); i++)
//	{
//		printf("%c",path[i]);
//	}
//	int ret=stat(file,&st);
//	if (ret == -1)
//	{
//		std::cout << "The requested resource does not exist" << std::endl;
//	
//	}
//	if (S_ISDIR(st.st_mode))//file是个目录
//	{
//		std::cout << "this is a DIR" << std::endl;
//		sendHead(cfd,200,file, "ok",st.st_size);//把状态行（状态码默认传200），响应头，空行一次性先发出去
//		sendDir(cfd,file);//把剩下的资源目录列表也发出去
//
//	}
//	else//file是个文件
//	{
//		std::cout << "this is a file" << std::endl;
//		sendHead(cfd, 200, file, "ok", st.st_size);//把状态行（默认传200），响应头，空行一次性先发出去
//		sendFile(cfd,file);//把剩下的文件内容发出去
//
//	}
//	return 0;
//}
//
//
//
//
////就绪的通信事件处理函数
//int recvrequest(int cfd,int epfd,char *buff,int buff_size)
//{
//	char buf[1024];
//	//int buff_size = sizeof(buff);
//	int buf_size = sizeof(buf);
//	memset(buf, 0, buf_size);
//	int total=0,len=0;
//	while ((len = recv(cfd, buf, buf_size, 0))>=0)
//	{
//		
//		if (len > 0)
//		{
//			if (total + len > buff_size)
//			{
//			
//			/*	memset(buf,0,len);*/
//				char* line = strstr(buff,"\r\n");
//				if (line == NULL)
//				{
//					printf("Sending response: Request line too large or invalid format");
//					return -1;
//				}
//				size_t length=line - buff;//只处理请求行，所以只算的数据长度（不算换行）
//				std::cout << "Parsing and responding to the request" << std::endl;
//				recvhttprequest(cfd,buff,length);
//				memset(buff, 0, total);
//				total = 0;
//				//因为只处理请求行，在recvhttprequest()函数中判断是否为请求行格式
//				
//			}
//			else
//			{
//				memcpy(buff+total,buf,len);//这里不能写strlen(buf)，因为数据可能是二进制
//				total += len;
//				memset(buf,0,len);
//			}
//			/*else
//			{
//				memcpy(buff + total, buf, len);
//				total += len;
//				memset(buf,0,len);
//			}*/
//		}
//		else if (len == 0)//连接结束断开
//		{
//			char* line = strstr(buff, "\r\n");
//			if (line == nullptr)
//			{
//				printf("Sending response: Request line too large or invalid format");
//				return -1;
//			}
//			size_t length = line - buff;//只处理请求行，所以只算的数据长度（不算换行）
//			std::cout << "Parsing and responding to the request" << std::endl;
//			recvhttprequest(cfd,buff,length);
//			memset(buff, 0, total);
//			total = 0;
//			//删除事件监视
//			int ret = epoll_ctl(epfd, EPOLL_CTL_DEL, cfd, nullptr);
//			if (ret < 0)
//			{
//				perror("epoll_ctl error");
//				return -1;
//			}
//			close(cfd);
//			std::cout << "client closed..." << std::endl;
//			return 0;
//		}
//	}
//	//recv函数返回-1，可能出错，也肯能没有数据可以读取了
//	if (errno == EAGAIN)//没数据可读了
//	{
//		char* line = strstr(buff,"\r\n");
//		if (line == nullptr)//没找到，但是是因为没读完导致的
//		{
//			return 0;
//		}
//		size_t length = line - buff;
//		std::cout << "Parsing and responding to the request" << std::endl;
//		recvhttprequest(cfd,buff,length);//把buff中剩余的数据发送出去
//		memset(buff, 0, total);
//		return 0;
//	}
//	else //出错了
//	{
//		perror("recv error");
//		return -1;
//	}
//
//	return 0;
//
//}
//
//
//
////主函数
//int epollrun(unsigned int port)
//{
//	//创建监听套接字
//	int lfd =socket(AF_INET, SOCK_STREAM, 0);
//	if (lfd < 0)
//	{
//		perror("socket error");
//		return -1;
//	}
//	sockaddr_in addr;//ipv4
//	addr.sin_family = AF_INET;
//	addr.sin_port = htons(port);
//	//int ret = inet_pton(AF_INET, "192.168.139.129",&addr.sin_addr);
//	addr.sin_addr.s_addr = INADDR_ANY;
//	int r=setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &addr, sizeof(addr));
//	if (r == -1)
//	{
//		perror("setsockopt error");
//		return -1;
//	}
//	int ret=bind(lfd,(struct sockaddr*)&addr,sizeof(addr));
//	if (ret==-1)
//	{
//		perror("bind error");
//		return -1;
//	}
//	ret = listen(lfd, 128);
//	if (ret == -1)
//	{
//		perror("listen error");
//		exit(-1);
//	}
//	int epfd = epoll_create(1024);//创建epoll框架
//	struct epoll_event ev,events[1024];
//	ev.data.fd = lfd;
//	ev.events = EPOLLIN|EPOLLET;
//	epoll_ctl(epfd,EPOLL_CTL_ADD,lfd,&ev);
//	uint size = sizeof(events) / sizeof(events[0]);
//	int num, cfd; bool flag=false;
//	while (1)
//	{
//		if (flag)
//		{
//			break;
//		}
//		//监听事件激活
//		std::cout << "wait Event ready" << std::endl;
//		num=epoll_wait(epfd,events,size,-1);
//		std::cout << "Event ready" << std::endl;
//		if (num < 0)
//		{
//			perror("epoll_wait error");
//			flag = true;
//			continue;
//		}
//		for (int i=0;i<num;i++)
//		{
//			cfd = events[i].data.fd;
//			if (cfd == lfd)
//			{
//				std::cout << "Ready event is a listening event, new connection arrived" << std::endl;
//				//建立新连接并添加至epoll框架
//				if (acceptconn(lfd, epfd, &ev) == -1)
//				{
//					continue;
//				}
//			}
//
//			else
//			{
//				char buff[4096];
//				std::cout << "Ready event is a communication event, read event ready" << std::endl;
//				//处理就绪的通信事件--有读事件就绪
//				if (recvrequest(cfd,epfd,buff,sizeof(buff))==-1)
//				{
//					continue;
//				}
//			}
//		}
//
//	}
//	//close(lfd);
//	return -1;
//	//ret=acceptconn(lfd,epfd,&ev);
//}
#include<iostream>
#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<sys/epoll.h>
#include<netinet/in.h>
#include<string.h>
#include<arpa/inet.h>
#include<error.h>
#include<errno.h>
#include<fcntl.h>
#include<string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <cctype> 
#include <string.h>
#include <stdio.h>
#include"IO-threadpool.h"


//通过文件得到content-type响应头的值
// 根据文件名返回 HTTP Content-Type
const char* get_content_type(const char* filename)
{
    // 获取最后一个 . （取后缀）
    const char* ext = strrchr(filename, '.');

    if (!ext) return "text/plain";  // 无后缀默认文本

    // HTML
    if (strcmp(ext, ".html") == 0 || strcmp(ext, ".htm") == 0)
        return "text/html";

    // 纯文本
    if (strcmp(ext, ".txt") == 0 || strcmp(ext, ".c") == 0 || strcmp(ext, ".h") == 0)
        return "text/plain";

    // CSS
    if (strcmp(ext, ".css") == 0)
        return "text/css";

    // JS
    if (strcmp(ext, ".js") == 0)
        return "application/javascript";

    // 图片
    if (strcmp(ext, ".jpg") == 0 || strcmp(ext, ".jpeg") == 0)
        return "image/jpeg";

    if (strcmp(ext, ".png") == 0)
        return "image/png";

    if (strcmp(ext, ".gif") == 0)
        return "image/gif";

    if (strcmp(ext, ".ico") == 0)
        return "image/x-icon";

    // JSON
    if (strcmp(ext, ".json") == 0)
        return "application/json";

    // 视频
    if (strcmp(ext, ".mp4") == 0)
        return "video/mp4";

    // 音频
    if (strcmp(ext, ".mp3") == 0)
        return "audio/mpeg";

    // 默认
    return "application/octet-stream";
}

int hexit(char c)
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }
    else if (c >= 'a' && c <= 'f')
    {
        return c - 'a' + 10;
    }
    else if (c >= 'A' && c <= 'F')
    {
        return c - 'A' + 10;
    }
    return -1;
}

//收到访问中文资源的请求时，对URL编码的路径进行解码
int decodMsg(char* path_out, char* path_in)
{
    bool flag = false;
    for (; *path_in != '\0'; ++path_out, ++path_in)
    {
        if (!flag)
        {
            if (path_in[2] == '\0')
            {
                flag = true;
            }
            if (*path_in == '%' && isdigit(path_in[1]) && isdigit(path_in[2]))
            {
                *path_out = hexit(path_in[1]) + hexit(path_in[2]);
                path_in += 2;
            }
            else
            {
                *path_out = *path_in;
            }
        }
        else
        {
            *path_out = *path_in;
        }

    }
    return 0;
}


//发送文件数据块
int sendFile(int cfd, char* file)
{
    char buf[4096];
    int fd = open(file, O_RDONLY);
    if (fd == -1)
    {
        perror("open error");
        return -1;
    }
    int len;
    while ((len = read(fd, buf, sizeof(buf))) > 0)
        //while (len=read(fd,buf,sizeof(buf))>0)
    {
        int ret = send(cfd, buf, len, 0);
        usleep(100);
        if (ret == -1)
        {
            perror("send error");
            close(fd);
            return -1;
        }
    }
    if (len == -1)
    {
        perror("read error");
        return -1;
    }
    return 0;
}


//发送目录数据块
int sendDir(int cfd, char* file)
{
    char buf[4096];
    struct dirent** list = nullptr;
    int num = scandir(file, &list, NULL, alphasort);
    if (num == -1)
    {
        perror("scandir error");
        return -1;
    }
    char path[1024]; struct stat st;
    sprintf(buf, "<html><head><title>%s</title></head><body><table>", file);
    for (int i = 0; i < num; i++)
    {
        sprintf(path, "%s/%s", file, list[i]->d_name);//得到资源目录下的每个文件/文件夹的完整路径
        int ret = stat(path, &st);
        if (ret == -1)
        {
            perror("stat error");
            continue;
        }
        if (S_ISDIR(st.st_mode))//是目录
        {
            sprintf(buf + strlen(buf), "<tr><td><a href=\"%s/\">%s</a></td><td>%ld</td></tr>", list[i]->d_name, list[i]->d_name, (long)st.st_size);
            free(list[i]);
        }
        else//是文件
        {
            sprintf(buf + strlen(buf), "<tr><td>%s</td><td>%ld</td></tr>", list[i]->d_name, st.st_size);
            free(list[i]);
        }
        send(cfd, buf, strlen(buf), 0);
        memset(path, 0, strlen(path));
        memset(buf, 0, strlen(buf));
    }
    sprintf(buf, "</body></table></html>");
    send(cfd, buf, strlen(buf), 0);
    free(list);
    return 0;
}

//发送响应除数据块的所有数据
int sendHead(int cfd, int status, char* file, const char* state, const char*type,size_t length)
{
    char buf[1024];
    sprintf(buf, "HTTP/1.1 %d %s\r\n", status, state);
    sprintf(buf + strlen(buf), "content-type: %s\r\ncontent-length: %ld", type, length);
    strcat(buf, "\r\n\r\n");
    int ret = send(cfd, buf, strlen(buf), 0);
    if (ret == -1)
    {
        perror("send error");
        return -1;
    }
    return 0;
}


//这里的fd是监听套接字
int acceptconn(int fd, int epfd, struct epoll_event* evs)
{
    std::cout << "enter accepconn " << std::endl;
    int afd = accept(fd, NULL, NULL);
    if (afd == -1)
    {
        perror("accept error");
        return -1;
    }
    std::cout << "get listen fd" << std::endl;
    int flag = fcntl(afd, F_GETFL);
    if (flag == -1) {
        perror("fcntl F_GETFL error");
        close(afd);
        return -1;
    }
    flag |= O_NONBLOCK;
    int ret = fcntl(afd, F_SETFL, flag);
    if (ret < 0)
    {
        perror("fcntl error");
        close(afd);
        return -1;
    }
    // 添加至 epoll，注意 data.fd 必须是 afd
    evs->data.fd = afd;
    evs->events = EPOLLIN | EPOLLET;
    ret = epoll_ctl(epfd, EPOLL_CTL_ADD, afd, evs);
    if (ret == -1) {
        perror("epoll_ctl add error");
        close(afd);
        return -1;
    }
    return afd;
}

//默认http协议，解析接收的请求行数据，并响应客户端请求
int recvhttprequest(int cfd, char* buff, size_t length)
{
    char method[6];//请求行的提交数据方式GET/POST
    char path[2048];//请求行的资源路径
    char way[24];//协议名称
    sscanf(buff, "%[^ ] %[^ ] %[^ ]", method, path, way);
    if (strcasecmp(method, "GET") != 0)//不区分大小写比较字符串
    {
        std::cout << "User request is too large, read data outside the request line，Or the request method is not GET" << std::endl;
        return -1;
    }
    char* file = nullptr;
    decodMsg(path, path);//把url编码的路径解码
   
    if (strcmp(path, "/") == 0)//用户访问的是资源根目录
    {
        sendHead(cfd, 200, file, "ok", get_content_type(".html"), -1);
       char f[] = {'.', '/'};
       file = f;
        sendDir(cfd, file);
    }
    else//用户访问的是资源根目录下的某个资源
    {
        file = path + 1;//去掉资源路径前的/，使用相对路径访问
    }
   struct stat st;
    int ret = stat(file, &st);
    if (ret == -1)
    {
        std::cout << "The requested resource does not exist" << std::endl;
        // 发送 404 响应
        const char* not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
        send(cfd, not_found, strlen(not_found), 0);
        return -1;  // 或者 return 0，但上层应关闭连接
    }
    if (S_ISDIR(st.st_mode))//file是个目录
    {
        std::cout << "this is a DIR" << std::endl;
        sendHead(cfd, 200, file, "ok", get_content_type(".html"),-1);//把状态行（状态码默认传200），响应头，空行一次性先发出去
        sendDir(cfd, file);//把剩下的资源目录列表也发出去

    }
    else//file是个文件
    {
        std::cout << "this is a file" << std::endl;
        sendHead(cfd, 200, file, "ok", get_content_type(file),st.st_size);//把状态行（默认传200），响应头，空行一次性先发出去
        usleep(100);
        sendFile(cfd, file);//把剩下的文件内容发出去

    }
    return 0;
}

//就绪的通信事件处理函数
int recvrequest(int cfd, int epfd)
{
    char buff[4096];
    char buf[1024];
    int buff_size = sizeof(buff);
    int buf_size = sizeof(buf);
    memset(buf, 0, buf_size);
    int total = 0, len = 0;
    while ((len = recv(cfd, buf, buf_size, 0)) >= 0)
    {

        if (len > 0)
        {
            if (total + len > buff_size)
            {

                /*    memset(buf,0,len);*/
                char* line = strstr(buff, "\r\n");
                if (line == NULL)
                {
                    printf("Sending response: Request line too large or invalid format");
                    return -1;
                }
                size_t length = line - buff;//只处理请求行，所以只算的数据长度（不算换行）
                std::cout << "Parsing and responding to the request" << std::endl;
                recvhttprequest(cfd, buff, length);
                memset(buff, 0, total);
                total = 0;
                //因为只处理请求行，在recvhttprequest()函数中判断是否为请求行格式

            }
            else
            {
                memcpy(buff + total, buf, len);//这里不能写strlen(buf)，因为数据可能是二进制
                total += len;
                memset(buf, 0, len);
            }
            /*else
            {
                memcpy(buff + total, buf, len);
                total += len;
                memset(buf,0,len);
            }*/
        }
        else if (len == 0)//连接结束断开
        {
            char* line = strstr(buff, "\r\n");
            if (line == nullptr)
            {
                printf("Sending response: Request line too large or invalid format");
                return -1;
            }
            size_t length = line - buff;//只处理请求行，所以只算的数据长度（不算换行）
            std::cout << "Parsing and responding to the request" << std::endl;
            recvhttprequest(cfd, buff, length);
            memset(buff, 0, total);
            total = 0;
            //删除事件监视
            int ret = epoll_ctl(epfd, EPOLL_CTL_DEL, cfd, nullptr);
            if (ret < 0)
            {
                perror("epoll_ctl error");
                return -1;
            }
            close(cfd);
            std::cout << "client closed..." << std::endl;
            return 0;
        }
    }
    //recv函数返回-1，可能出错，也肯能没有数据可以读取了
    if (errno == EAGAIN)//没数据可读了
    {
        char* line = strstr(buff, "\r\n");
        if (line == nullptr)//没找到，但是是因为没读完导致的
        {
            return 0;
        }
        size_t length = line - buff;
        std::cout << "Parsing and responding to the request" << std::endl;
        recvhttprequest(cfd, buff, length);//把buff中剩余的数据发送出去
        memset(buff, 0, total);
        return 0;
    }
    else //出错了
    {
        perror("recv error");
        return -1;
    }

    return 0;

}


//主函数
int epollrun(unsigned int port)
{
    //创建监听套接字
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0)
    {
        perror("socket error");
        return -1;
    }
    sockaddr_in addr;//ipv4
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    //int ret = inet_pton(AF_INET, "192.168.139.129",&addr.sin_addr);
    addr.sin_addr.s_addr = INADDR_ANY;
    int r = setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &addr, sizeof(addr));
    if (r == -1)
    {
        perror("setsockopt error");
        return -1;
    }
    int ret = bind(lfd, (struct sockaddr*)&addr, sizeof(addr));
    if (ret == -1)
    {
        perror("bind error");
        return -1;
    }
    ret = listen(lfd, 128);
    if (ret == -1)
    {
        perror("listen error");
        exit(-1);
    }
    int epfd = epoll_create(1024);//创建epoll框架
    struct epoll_event ev, events[1024];
    ev.data.fd = lfd;
    ev.events = EPOLLIN | EPOLLET;
    epoll_ctl(epfd, EPOLL_CTL_ADD, lfd, &ev);
    ThreadPool pool{};
    pool.SetMode(Mode::MODE_COAHCHED);
    pool.start(4);
    uint size = sizeof(events) / sizeof(events[0]);
    int num, cfd; bool flag = false;
    while (1)
    {
        if (flag)
        {
            break;
        }
        //监听事件激活
        std::cout << "wait Event ready" << std::endl;
        num = epoll_wait(epfd, events, size, -1);
        std::cout << "Event ready" << std::endl;
        if (num < 0)
        {
            perror("epoll_wait error");
            flag = true;
            continue;
        }
        for (int i = 0; i < num; i++)
        {
            cfd = events[i].data.fd;
            if (cfd == lfd)
            {
                std::cout << "Ready event is a listening event, new connection arrived" << std::endl;
                //建立新连接并添加至epoll框架
                if (acceptconn(lfd, epfd, &ev) == -1)
                {
                    continue;
                }
            }

            else
            {
                std::cout << "Ready event is a communication event, read event ready" << std::endl;
                //处理就绪的通信事件--有读事件就绪
                /*if (recvrequest(cfd, epfd, buff, sizeof(buff)) == -1)
                {
                    continue;
                }*/
                pool.tasksubmit(recvrequest, cfd, epfd);
            }
        }

    }
    //close(lfd);
    return -1;
    //ret=acceptconn(lfd,epfd,&ev);
}

//int main(int argc, char* argv[])//写入端口与资源根目录
//{
//    std::cout << "project start " << std::endl;
//    if (argc < 3)
//    {
//        std::cout << "Please enter in the format: Port: Resource Root Directory:" << std::endl;
//        exit(-1);
//    }
//    else if (argc == 3)
//    {
//        chdir(argv[2]);//设置资源根目录
//        unsigned int port = atoi(argv[1]);
//        std::cout << "Server start success" << std::endl;
//        if ((epollrun(port)) == -1)
//        {
//            std::cout << "creating epoll fail " << std::endl;
//            exit(-1);
//        }
//        return 0;
//    }
//
//}
