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

#include "LineManager.h"
#include "Utilities.h"
#include <fstream>
#include <algorithm>
#include <utility>
namespace seneca{

    LineManager::LineManager(const std::string& file, const std::vector<Workstation*>& stations){
        std::ifstream input(file);

        if (!input){
            throw std::string("Unable to open file");
        }

        Utilities u;
        u.setDelimiter('|');
        std::string str;

        while (std::getline(input, str)){
            size_t position = 0;
            bool more = true;

            std::string name = u.extractToken(str, position, more);

            auto current = std::find_if(stations.begin(), stations.end(),[&](Workstation* station){
                return station->getItemName() == name;
            });

            if (current == stations.end()){
                throw std::string("Station not found");
            }

            m_activeLine.push_back(*current);

            if (more){
                std::string nextName = u.extractToken(str, position, more);

                auto next = std::find_if(stations.begin(), stations.end(), [&](Workstation* station){
                        return station->getItemName() == nextName;
                    });

                if (next == stations.end()){
                    throw std::string("Next station not found");
                }
                (*current)->setNextStation(*next);
            }else{
                (*current)->setNextStation(nullptr);
            }
        }

        auto first = std::find_if(m_activeLine.begin(), m_activeLine.end(),[&](Workstation* station){
            return std::none_of(m_activeLine.begin(), m_activeLine.end(),[&](Workstation* other){
                return other->getNextStation() == station;
            });
        });
        if (first == m_activeLine.end()){
            throw std::string("First station not found");
        }
        m_firstStation = *first;
        m_cntCustomerOrder = g_pending.size();
    }

    void LineManager::reorderStations(){
        m_activeLine.clear();
        Workstation* station = m_firstStation;
        while (station != nullptr){
            m_activeLine.push_back(station);
            station = station->getNextStation();
        }
    }

    bool LineManager::run(std::ostream& os){
        static size_t count = 0;
        count++;
        os << "Line Manager Iteration: " << count << std::endl;
        if (!g_pending.empty()){
            *m_firstStation += std::move(g_pending.front());
            g_pending.pop_front();
        }

        for (size_t i = 0; i < m_activeLine.size(); i++){
            m_activeLine[i]->fill(os);
        }

        for (size_t i = 0; i < m_activeLine.size(); i++){
            m_activeLine[i]->attemptToMoveOrder();
        }
        return g_completed.size() + g_incomplete.size() == m_cntCustomerOrder;
    }

    void LineManager::display(std::ostream& os) const{
        for (size_t i = 0; i < m_activeLine.size(); i++){
            m_activeLine[i]->display(os);
        }
    }
}