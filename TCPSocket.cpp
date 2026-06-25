/* Компиляция:
 *   g++ main.cpp
 */

#include "TCPSocket.h"

#include <string>
#include <cstring>
#include <cerrno>
#include <stdexcept>

/* Сетевая часть:
 *   sys/socket.h - struct sockaddr
 *                - socket()
 *                - bind()
 *                - listen()
 *                - accept()
 *                - connect()
 *   
 * POSIX.1-2008 (POSIX.1-2001)
 *   netinet/in.h - struct in_addr
 *                - struct sockaddr_in
 *   
 *   sys/socket.h
 *   netinet/in.h
 *   arpa/inet.h  - inet_aton()
 *                - inet_ntoa()
 *   
 *   arpa/inet.h  - htons()
 *                - ntohs()
 *   
 *   sys/types.h
 *   sys/socket.h
 *   netdb.h      - getaddrinfo()
 *   
 *   sys/socket.h
 *   netdb.h      - getnameinfo()
 */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

/* Мультиплексирование:
 *   sys/select.h - struct fd_set
 *                - FD_ZERO()
 *                - FD_SET()
 *                - select()
 *   
 *   fcntl.h      - fcntl()
 */
#include <sys/select.h>
#include <fcntl.h>

/* Интерфейс POSIX */
#include <unistd.h>

#if __cplusplus < 201103L
TCPSocket::TCPSocket(const TCPSocket& other)
{
  sock = other.sock;
  memcpy(&sock_addr, &other.sock_addr, sizeof(sock_addr));
}
#endif

TCPSocket::TCPSocket()
{
  sock = -1;
  memset(&sock_addr, 0x00, sizeof(sock_addr));
  sock_addr.sin_family      = AF_INET;
}

TCPSocket::TCPSocket(const char* addr, unsigned short port)
{
  if( inet_aton(addr, &sock_addr.sin_addr) == 0 ) {
    int ret;
    struct addrinfo* reply;
    struct addrinfo* r;
    ret = getaddrinfo(addr, 0, 0, &reply);
    if( ret != 0 ) {
      std::string err("getaddrinfo(): ");
      err.append(gai_strerror(ret));
      throw std::runtime_error(err);
    }
    
    for(r = reply; r != 0; r = r->ai_next) {
      if( r->ai_family == AF_INET ) break;
    }
    if( r == 0 ) throw std::runtime_error("bad address");
    
    memcpy(&sock_addr.sin_addr, &reinterpret_cast<struct sockaddr_in*>(r->ai_addr)->sin_addr, sizeof(sock_addr.sin_addr));
  }
  
  sock = ::socket(AF_INET, SOCK_STREAM, 0);
  if( sock == -1 ) {
    std::string err("socket(): ");
    err.append(strerror(errno));
    throw std::runtime_error(err);
  }
  
  sock_addr.sin_family      = AF_INET;
  sock_addr.sin_port        = htons(port);
}

TCPSocket::TCPSocket(int sockfd, const struct sockaddr_in* peer_addr)
{
  sock = sockfd;
  sock_addr.sin_family      = AF_INET;
  sock_addr.sin_port        = peer_addr->sin_port;
  sock_addr.sin_addr.s_addr = peer_addr->sin_addr.s_addr;
}

void TCPSocket::bind()
{
  if( ::bind(sock, reinterpret_cast<struct sockaddr*>(&sock_addr), sizeof(sock_addr)) == -1 ) {
    std::string err("bind(): ");
    err.append(strerror(errno));
    throw std::runtime_error(err);
  }
}

void TCPSocket::listen(int backlog)
{
  if( ::listen(sock, backlog) == -1 ) {
    std::string err("listen(): ");
    err.append(strerror(errno));
    throw std::runtime_error(err);
  }
}

TCPSocket* TCPSocket::accept()
{
  int peer;
  unsigned int peer_addr_len = sizeof(struct sockaddr_in);
  struct sockaddr_in peer_addr;
  if( (peer=::accept(sock, reinterpret_cast<struct sockaddr*>(&peer_addr), &peer_addr_len)) != -1 )
  {
    return new TCPSocket(peer, &peer_addr);
  }
  return 0;
}

bool TCPSocket::accept(TCPSocket & s)
{
  unsigned int peer_addr_len = sizeof(struct sockaddr_in);
  if( (s.sock=::accept(sock, reinterpret_cast<struct sockaddr*>(&s.sock_addr), &peer_addr_len)) != -1 )
  {
    return true;
  }
  return false;
}

void TCPSocket::connect()
{
  if( ::connect(sock, reinterpret_cast<struct sockaddr*>(&sock_addr), sizeof(sock_addr)) == -1 ) {
    std::string err("connect(): ");
    err.append(strerror(errno));
    throw std::runtime_error(err);
  }
}

bool TCPSocket::read(char* buf, size_t size)
{
  count = 0;
  ssize_t ret=::recv(sock, buf, size, 0);
  if( ret < 1 ) {
    return false;
  }
  count = static_cast<size_t>(ret);
  return true;
}

bool TCPSocket::getline(char* buf, size_t size)
{
  for(count = 0; count < size; ++count)
  {
    ssize_t ret=::recv(sock, buf+count, 1, 0);
    if( ret < 1 ) {
      return false;
    }
    if( buf[count] == '\n' ) {
      buf[count] = 0;
      break;
    }
  }
  return true;
}

bool TCPSocket::write(const char* buf, size_t size)
{
  ssize_t ret=::send(sock, buf, size, 0);
  if( ret == -1 ) {
    return false;
  }
  if( ret < size ) {
    return false;
  }
  return true;
}

void TCPSocket::close()
{
  if(sock != -1) {
    ::close(sock);
    sock = -1;
  }
}

bool TCPSocket::readyRead()
{
  return waitForReadyRead(1);
}

bool TCPSocket::waitForReadyRead(long msec)
{
  fd_set s;
  FD_ZERO(&s);
  FD_SET(sock, &s);
  
  struct timeval t;
  t.tv_sec = 0;
  t.tv_usec = msec*1000;
  
  int ret = select(sock+1, &s, 0, 0, &t);
  if( ret == -1 ) {
    std::string err("select(): ");
    err.append(strerror(errno));
    throw std::runtime_error(err);
  }
  if( ret )
    return true;
  
  return false;
}

size_t TCPSocket::gcount() const
{
  return count;
}

TCPSocket::~TCPSocket()
{
  close();
}

