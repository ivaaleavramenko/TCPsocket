#ifndef  TCPSocket_h
#define  TCPSocket_h

#include <stdexcept>
#include <netinet/in.h>

class TCPSocket {
    int sock;
    struct sockaddr_in sock_addr;
    size_t count;
    
#if __cplusplus < 201103L
    TCPSocket(const TCPSocket& other);
#else
    TCPSocket(const TCPSocket& other) = delete ;
#endif
    
  public:
    TCPSocket();
    TCPSocket(const char* addr, unsigned short port);
    TCPSocket(int sockfd, const struct sockaddr_in* peer_addr);
    
    void bind();
    void listen(int backlog = 0);
    TCPSocket* accept();
    bool accept(TCPSocket & s);
    void connect();
    bool read(char* buf, size_t size);
    bool getline(char* buf, size_t size);
    bool write(const char* buf, size_t size);
    void close();
    
    bool readyRead();
    bool waitForReadyRead(long msec = 30000);
    size_t gcount() const;
    
   ~TCPSocket();
};

#endif //TCPSocket_h

