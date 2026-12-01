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

#ifndef SENECA_STATION_H
#define SENECA_STATION_H
#include <iostream>
#include <string>
namespace seneca{

    class Station{
        int m_id{};
        std::string m_name;
        std::string m_description;
        size_t m_serial{};
        size_t m_quantity{};

        static size_t m_widthField;
        static int id_generator;
    public:

        Station(const std::string& str);

        const std::string& getItemName() const;
        size_t getNextSerialNumber();
        size_t getQuantity() const;
        void updateQuantity();
        void display(std::ostream& os, bool full) const;
    };
}

#endif