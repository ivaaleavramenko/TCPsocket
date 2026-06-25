#include "HTTP.h"

#ifdef DEBUG
#include <iostream>
void print_smatch(const std::smatch& m) {
  std::cerr << "size(): " << m.size() << std::endl;
  for(size_t i = 0; i < m.size(); ++i)
    std::cerr << "m[" << i << "]: " << m[i] << std::endl;
}
#endif

const std::regex HTTP::http_version{R"(HTTP/(\d+.\d+))"};
const std::regex HTTP::http_field{R"(^([A-Za-z-]+): (([0-9A-Za-z-+/.\(?\)=*:;_]+,? ?)+))"};

const std::string& HTTP::Version() const
{
  return version;
}

const std::string& HTTP::Connection() const
{
  return connection;
}

const std::string& HTTP::Length() const
{
  return length;
}

void HTTP::Parse(const std::string& str)
{
  std::string tmp = str;
  
  // Объект для хранения результата сопоставления
  // регулярного выражения (std::match_results).
  std::smatch m;
  
  if(std::regex_search(tmp, m, http_version))
  {
#ifdef DEBUG
    std::cerr << "regex_search()" << std::endl;
    print_smatch(m);
#endif
    version = m[1];
    
    tmp.erase(m.position(), m.length());
    if(m.position() != 0) tmp.erase(0, m.position());
    if(tmp[0] == '\r') tmp.erase(0, 1);
    if(tmp[0] == '\n') tmp.erase(0, 1);
#ifdef DEBUG
    std::cerr << "# " << tmp << std::endl;
#endif
    while(true)
    {
      if(std::regex_search(tmp, m, http_field))
      {
#ifdef DEBUG
        std::cerr << "regex_search()" << std::endl;
        print_smatch(m);
#endif
        fields[m[1]] = m[2];
        if(m[1] == "Connection") connection = m[2];
	else if(m[1] == "Content-Length") length = m[2];
        
        tmp.erase(m.position(), m.length());
        if(tmp[m.position()] == '\r') tmp.erase(m.position(), 1);
        if(tmp[m.position()] == '\n') tmp.erase(m.position(), 1);
      }
      else
      {
        if(tmp[0] == '\r') break;
#ifdef DEBUG
        std::cerr << "# " << tmp << std::endl;
#endif
      }
    }
  }
}

