/*
Name: Carlos Andres Ramirez Moreno
Seneca Email: caramirez-moreno@myseneca.ca
Student ID: 120847256
Date: December 1, 2026

I declare that this submission is the result of my own work
and I only copied the code that my professor provided to
complete my assignments. This submitted piece of work has
not been shared with any other student or 3rd party content
provider.
*/

#include "Utilities.h"
namespace seneca{
    
    char Utilities::m_delimiter = ',';

    void Utilities::setFieldWidth(size_t newWidth){
        m_widthField = newWidth;
    }

    size_t Utilities::getFieldWidth()const{
        return m_widthField;
    }

    void Utilities::setDelimiter(char newDelimiter){
        m_delimiter = newDelimiter;
    }

    char Utilities::getDelimiter(){
        return m_delimiter;
    }

    std::string Utilities::extractToken(const std::string& str, size_t& next_pos, bool& more){
        size_t end = str.find(m_delimiter, next_pos);
        
        if(end == next_pos){
            more = false;
            throw std::string("No token");
        }
        
        std::string token = str.substr(next_pos, end - next_pos);
        
        while(!token.empty() && token.front() == ' '){
            token.erase(0, 1);
        }
        
        while(!token.empty() && token.back() == ' '){
            token.pop_back();
        }
        
        if(end == std::string::npos){
            more = false;
            next_pos = str.length();
        }else{
            more = true;
            next_pos = end + 1;
        }
        if(token.length() > m_widthField){
            m_widthField = token.length();
        }
        return token;
    }

}