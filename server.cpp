#include <iostream>
#if __cplusplus > 199711L
#include <thread>
#include <mutex>
#endif
#include "TCPSocket.h"
#include "HTTP.h"

std::mutex out;

// Обработчик клиентского соединения.
void func(TCPSocket *cli)
{
  char buf[2048];
  while(cli->waitForReadyRead(5000))
  {
    bool header = true;
    std::string request;
    while(header && cli->readyRead())
    {
      if( cli->getline(buf,2048) )
      {
        request.append(buf);
        if( cli->gcount() == 1 && buf[0] == '\r' ) header = false;
      }
      else
      {
        cli->close();
        break;
      }
    }
    HTTP http;
    http.Parse(request);
    out.lock();
    std::cerr << "Got HTTP/" << http.Version()
              << " requst with connection type '" << http.Connection() << "'"
              << " and ";
    if( http.Length() == "0" ) std::cerr << "no";
    else std::cerr << http.Length() << " bytes of";
    std::cerr << " data" << std::endl;
    out.unlock();
    if( cli->write("HTTP/1.0 200 OK\r\nContent-Length: 0\r\n\r\n", 19+19) ) ;
    else break;
  }
  cli->close();
}

int main()
{
  TCPSocket srv("127.0.0.1", 80);
  srv.bind();
  srv.listen();
  
  TCPSocket* cli;
  while( (cli = srv.accept()) != 0 )
  {
#if __cplusplus > 199711L
    new std::thread(func, cli);
#else
    func(cli);
    delete cli;
#endif
  }
  
  srv.close();
  
  return 0;
}

