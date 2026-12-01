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

#include "Station.h"
#include "Utilities.h"
#include <iomanip>
namespace seneca{

    size_t Station::m_widthField = 0;
    int Station::id_generator = 0;

    Station::Station(const std::string& str){
        Utilities u;
        size_t position = 0;
        bool more = true;
        
        m_id = ++id_generator;
        
        m_name = u.extractToken(str, position, more);
        m_serial = std::stoul(u.extractToken(str, position, more));
        m_quantity = std::stoul(u.extractToken(str, position, more));
        
        if (u.getFieldWidth() > m_widthField){
            m_widthField = u.getFieldWidth();
        }
        m_description = u.extractToken(str, position, more);
    }

    const std::string& Station::getItemName() const{
        return m_name;
    }

    size_t Station::getNextSerialNumber(){
        return m_serial++;
    }

    size_t Station::getQuantity() const{
        return m_quantity;
    }

    void Station::updateQuantity(){
        if (m_quantity > 0){
            m_quantity--;
        }
    }

    void Station::display(std::ostream& os, bool full) const{
        os << std::right << std::setfill('0')
           << std::setw(3) << m_id << " | ";

        os << std::left << std::setfill(' ')
           << std::setw(m_widthField) << m_name << " | ";

        os << std::right << std::setfill('0')
           << std::setw(6) << m_serial << " | ";

        if (full){
            os << std::setfill(' ') << std::setw(4)
               << m_quantity << " | " << m_description;
        }
        os << std::setfill(' ') << std::endl;
    }
}