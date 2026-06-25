#ifndef  HTTP_h
#define  HTTP_h

#if __cplusplus < 201103L
#error "C++11 or above needed!"
#endif
#include <regex>

#include <string>
#include <map>

class HTTP
{
    // Регулярное выражение для HTTP-Version (см. RFC1945 пункт 3.1)
    static const std::regex http_version;
    
    // Регулярное выражение для полей HTTP-заголовка (см. RFC1945 пункт 10)
    static const std::regex http_field;
    
    std::string version    = "1.0";
    std::string connection = "close";
    std::string length     = "0";
    
    std::map<std::string, std::string> fields;
    
  public:
    const std::string& Version() const;
    const std::string& Connection() const;
    const std::string& Length() const;
    
    void Parse(const std::string& str);
};

#endif //HTTP_h

