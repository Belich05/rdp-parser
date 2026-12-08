#pragma once
#include <string_view>
#include <stdexcept>
#include <string>
double run_process(std::string_view input);
class ParseError:public std::runtime_error{
    std::size_t m_pos{};
public:
    ParseError(const std::string& message, std::size_t pos): std::runtime_error(message), m_pos(pos){
    }
    inline std::size_t pos()const{return m_pos;}
};
class TokenError : public std::runtime_error {
    std::size_t m_index;

public:
    TokenError(const std::string& message, std::size_t index)
            : std::runtime_error(message), m_index(index) {}
    inline std::size_t index() const { return m_index; }
};