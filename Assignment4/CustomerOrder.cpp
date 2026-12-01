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

#include "CustomerOrder.h"
#include "Utilities.h"
#include <iomanip>
#include <utility>
#include <vector>
namespace seneca{
    size_t CustomerOrder::m_widthField = 0;

    CustomerOrder::CustomerOrder(const std::string& str){
        Utilities u;
        size_t position = 0;
        bool more = true;
        m_name = u.extractToken(str, position, more);
        m_product = u.extractToken(str, position, more);

        std::vector<std::string> items;

        while (more){
            items.push_back(u.extractToken(str, position, more));
        }

        m_cntItem = items.size();
        m_lstItem = new Item*[m_cntItem]{};

        try{
            for (size_t i = 0; i < m_cntItem; i++){
                m_lstItem[i] = new Item(items[i]);
            }
        }
        catch (...){
            for (size_t i = 0; i < m_cntItem; i++){
                delete m_lstItem[i];
            }
            delete[] m_lstItem;
            throw;
        }
        if (u.getFieldWidth() > m_widthField){
            m_widthField = u.getFieldWidth();
        }
    }
    
    CustomerOrder::CustomerOrder(const CustomerOrder& other){
        throw std::string("Cannot make copies");
    }

    CustomerOrder::CustomerOrder(CustomerOrder&& other)noexcept{
        *this = std::move(other);
    }

    CustomerOrder& CustomerOrder::operator=(CustomerOrder&& other)noexcept{
        if (this != &other){
            for (size_t i = 0; i < m_cntItem; i++){
                delete m_lstItem[i];
            }
            delete[] m_lstItem;

            m_name = std::move(other.m_name);
            m_product = std::move(other.m_product);
            m_cntItem = other.m_cntItem;
            m_lstItem = other.m_lstItem;

            other.m_cntItem = 0;
            other.m_lstItem = nullptr;
        }
        return *this;
    }

    CustomerOrder::~CustomerOrder(){
        for(size_t i = 0; i < m_cntItem; i++){
            delete m_lstItem[i];
        }
        delete[] m_lstItem;
    }
    
    bool CustomerOrder::isOrderFilled() const{
        for (size_t i = 0; i < m_cntItem; i++){
            if (!m_lstItem[i]->m_isFilled){
                return false;
            }
        }
        return true;
    }

    bool CustomerOrder::isItemFilled(const std::string& itemName) const{
        for (size_t i = 0; i < m_cntItem; i++){
            if (m_lstItem[i]->m_itemName == itemName &&
                !m_lstItem[i]->m_isFilled){
                return false;
            }
        }

        return true;
    }

    void CustomerOrder::fillItem(Station& station, std::ostream& os){
        for (size_t i = 0; i < m_cntItem; i++){
            if (m_lstItem[i]->m_itemName == station.getItemName() && !m_lstItem[i]->m_isFilled){
                if (station.getQuantity() > 0){
                    m_lstItem[i]->m_serialNumber = station.getNextSerialNumber();
                    m_lstItem[i]->m_isFilled = true;
                    station.updateQuantity();
                    
                    os << "    Filled " << m_name << ", " << m_product << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                }else{
                    os << "    Unable to fill " << m_name << ", " << m_product << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                }
                break;
            }
        }
    }

        void CustomerOrder::display(std::ostream& os) const{
            os << m_name << " - " << m_product << std::endl;
            
            for (size_t i = 0; i < m_cntItem; i++){
            os << "[" << std::right << std::setfill('0') << std::setw(6) << m_lstItem[i]->m_serialNumber << "] ";
            os << std::left << std::setfill(' ') << std::setw(m_widthField) << m_lstItem[i]->m_itemName;
            os << " - ";
            if (m_lstItem[i]->m_isFilled){
                os << "FILLED";
            }
            else{
                os << "TO BE FILLED";
            }
            os << std::endl;
        }
    }
}