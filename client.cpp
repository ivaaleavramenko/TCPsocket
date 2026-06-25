#include <iostream>
#include <string>

#include "TCPSocket.h"

int main()
{
  std::string addr("127.0.0.1");
  TCPSocket cli(addr.c_str(), 80);
  cli.connect();
  
  std::string req;
  req.append("GET / HTTP/1.0\r\n");
  req.append("Host: 127.0.0.1\r\n");
  req.append("User-Agent: Links (2.30; Linux 6.10.6 x86_64; GNU C 14.1; text)\r\n");
  req.append("Accept: */*\r\n");
  req.append("Accept-Language: en,*;q=0.1\r\n");
  req.append("Accept-Encoding: gzip, deflate, br, zstd, bzip2, lzma, lzma2, lzip\r\n");
  req.append("Accept-Charset: us-ascii,ISO-8859-1,ISO-8859-2,ISO-8859-3,ISO-8859-4,ISO-8859-5,ISO-8859-6,ISO-8859-7,ISO-8859-8,ISO-8859-9,ISO-8859-10,ISO-8859-13,ISO-8859-14,ISO-8859-15,ISO-8859-16,windows-1250,windows-1251,windows-1252,windows-1256,windows-1257,cp437,cp737,cp850,cp852,cp866,x-cp866-u,x-mac,x-mac-ce,x-kam-cs,koi8-r,koi8-u,koi8-ru,TCVN-5712,VISCII,utf-8\r\n");
  req.append("Connection: keep-alive\r\n");

  //req.append("GET / HTTP/1.0\r\n");
  //req.append("Host: 127.0.0.1\r\n");
  req.append("Accept: text/html, text/plain, text/sgml, text/css, */*;q=0.01\r\n");
//  req.append("Accept: text/html, text/plain\r\n");
  req.append("Accept-Encoding: gzip, compress, bzip2, br\r\n");
  req.append("Accept-Language: en\r\n");
  req.append("User-Agent: Lynx/2.9.2 libwww-FM/2.14 SSL-MM/1.4.1 OpenSSL/3.3.1\r\n");
  
  //req.append("GET / HTTP/1.0\r\n");
  //req.append("Host: 127.0.0.1\r\n");
  req.append("User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:128.0) Gecko/20100101 Firefox/128.0\r\n");
  req.append("Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,image/png,image/svg+xml,*/*;q=0.8\r\n");
  req.append("Accept-Language: en-US,en;q=0.5\r\n");
  req.append("Accept-Encoding: gzip, deflate, br, zstd\r\n");
  req.append("DNT: 1\r\n");
  req.append("Sec-GPC: 1\r\n");
  req.append("Connection: keep-alive\r\n");
  req.append("Upgrade-Insecure-Requests: 1\r\n");
  req.append("Sec-Fetch-Dest: document\r\n");
  req.append("Sec-Fetch-Mode: navigate\r\n");
  req.append("Sec-Fetch-Site: none\r\n");
  req.append("Sec-Fetch-User: ?1\r\n");
  req.append("Priority: u=0, i\r\n");
  
  //req.append("GET / HTTP/1.0\r\n");
  //req.append("Host: 127.0.0.1\r\n");
  req.append("User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:128.0) Gecko/20100101 Firefox/128.0\r\n");
  req.append("Accept: image/avif,image/webp,image/png,image/svg+xml,image/*;q=0.8,*/*;q=0.5\r\n");
  req.append("Accept-Language: en-US,en;q=0.5\r\n");
  req.append("Accept-Encoding: gzip, deflate, br, zstd\r\n");
  req.append("DNT: 1\r\n");
  req.append("Sec-GPC: 1\r\n");
  req.append("Connection: keep-alive\r\n");
  req.append("Referer: http://127.0.0.1/\r\n");
  req.append("Sec-Fetch-Dest: image\r\n");
  req.append("Sec-Fetch-Mode: no-cors\r\n");
  req.append("Sec-Fetch-Site: same-origin\r\n");
  req.append("Priority: u=6\r\n");
  
  req.append("\r\n");

  if( cli.write(req.c_str(), req.length()) )
  {
    char buf[1024];
    cli.waitForReadyRead(5000);
    while(cli.readyRead())
    {
      if(cli.read(buf,1024))
        std::cerr.write(buf, cli.gcount());
      else break;
    }
  }
  
  cli.close();
  
  return 0;
}

