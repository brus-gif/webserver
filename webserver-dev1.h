#ifndef WEBSEVER_DEV1_H 
#define WEBSEVER_DEV1_H

int epollrun(unsigned int port);
int acceptconn(int fd,int epfd,struct epoll_event evs);
int recvrequest(int cfd,int epfd,char*buff,int buff_size);
int recvhttprequest(int cfd, char*buff,size_t length);
int sendHead(int cfd, int status, char* file, const char* state,  size_t length);
int sendFile(int cfd, char* file);
const char* get_content_type(const char* filename);
int sendDir(int cfd, char* file);
int sendFile(int cfd, char*file);
int decodMsg(char*path_out,char*path_in );
int hexit(char c);



#endif // WEBSEVER_DEV1_H



