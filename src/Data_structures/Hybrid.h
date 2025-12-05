#include <iostream>
#include <unordered_map>
#include <deque>
#include <vector>
#include <chrono>
#include <algorithm>
#include <regex>
#include "../Utils/menu.h"
#include "../Utils/additional.h"
#include "Data_structureS.h"
#include "Heap.h"
#include "AVL.h"
#include "../DBmanagment/DataManager.h"
#include <sstream>
#include <iomanip>
#include <memory>

using namespace std;
using namespace chrono;


class HybridAgenda : public DataStructureS {
private:
    unordered_map<string, vector<shared_ptr<event>>> agendaByDate;
    unordered_map<string, vector<shared_ptr<event>>> agendaByType;
    deque<shared_ptr<event>> recentEvents;
    Heap priorityHeap;
    AVL avl;

public:
    void add(shared_ptr<event> ev) override {
        // Directly add the event to the containers
        agendaByDate[ev->date].push_back(ev);
        agendaByType[ev->type].push_back(ev);
        // Add to recent events deque if favorited
        if (ev->fav)
            recentEvents.push_back(ev);

        // Add to priority heap and AVL
        // Check if the event has a keyword before adding to AVL
        if (!ev->keyword.empty())
        avl.add(ev);
        // Add to priority heap
        if(ev->priority != 10)
        priorityHeap.add(ev);

    }
    void removeFromAgendaByType(unordered_map<string, vector<shared_ptr<event>>>& agendaByType, shared_ptr<event> ev) {
    auto it = agendaByType.find(ev->type);
    if (it != agendaByType.end()) {
        auto& vec = it->second;
        vec.erase(remove_if(vec.begin(), vec.end(),
                            [&](shared_ptr<event>& e) {
                                return e->title == ev->title;
                            }),
                  vec.end());

        // Clean up the key if the vector is empty
        if (vec.empty()) {
            agendaByType.erase(it);
        }
    }
}
    void removeFromAgendaByTypes(unordered_map<string, vector<shared_ptr<event>>>& agendaByType, shared_ptr<event> ev) {
    auto it = agendaByType.find(ev->type);
    if (it != agendaByType.end()) {
        auto& vec = it->second;
        vec.erase(remove_if(vec.begin(), vec.end(),
                            [&](shared_ptr<event>& e) {
                                return e->title == ev->title;
                            }),
                  vec.end());

        // Clean up the key if the vector is empty
        if (vec.empty()) {
            agendaByType.erase(it);
        }
    }
}
    void remove(shared_ptr<event> ev) override {
        bool removed = false;

        // Remove from agendaByDate
        auto& listByDate = agendaByDate[ev->date];
        listByDate.erase(remove_if(listByDate.begin(), listByDate.end(), [&](shared_ptr<event>& e) { return e->title == ev->title; }), listByDate.end());
        if (listByDate.empty()) agendaByDate.erase(ev->date);

        // Remove from agendaByType
        auto& listByType = agendaByType[ev->type];
        listByType.erase(remove_if(listByType.begin(), listByType.end(), [&](shared_ptr<event>& e) { return e->title == ev->title; }), listByType.end());
        if (listByType.empty()) agendaByType.erase(ev->type);

        // Remove from recent events deque
        if (ev->fav) {
            recentEvents.erase(remove_if(recentEvents.begin(), recentEvents.end(), [&](shared_ptr<event>& e) { return e->title == ev->title && e->date == ev->date; }), recentEvents.end());
        }

        // Remove from heap and AVL
        priorityHeap.remove(ev);
        if(!ev->keyword.empty())
        avl.remove(ev);
         Agenda::removeItem();
        cout << "🗑️  Event \"" << ev->title << "\" removed.\n";
    }

    shared_ptr<event> search(shared_ptr<event> ev) override {
        // Search by date
        regex titleRegex(ev->title, regex_constants::icase); 
        if (!ev->date.empty() && agendaByDate.count(ev->date)) {
            for (auto& e : agendaByDate[ev->date]) {
                if (regex_search(e->title, titleRegex)) {
                     displayEvent(e);
                    return e;  // Return the found event
                }
            }
        }

        // Search by type
        if (!ev->type.empty() && agendaByType.count(ev->type)) {
            for (auto& e : agendaByType[ev->type]) {
                if (regex_search(e->title, titleRegex)) {
                    displayEvent(e);
                    return e;
                }
            }
        }

        // Search AVL tree
        shared_ptr<event> res = avl.search(ev);
        if (res) {
            displayEvent(res);
            return res;
        }

        cout << "❌ No event found.\n";
        return nullptr;
    }

    system_clock::time_point stringToTimePoint(const string& dateStr) {
        tm timeStruct = {};
        istringstream ss(dateStr);
        ss >> get_time(&timeStruct, "%Y-%m-%d");
        if (ss.fail()) {
            cerr << "❌ Failed to parse date: " << dateStr << endl;
            return system_clock::now();
        }
        time_t tt = mktime(&timeStruct);
        return system_clock::from_time_t(tt);
    }

    vector<shared_ptr<event>> filterEventsByRange(const string& startDate, const string& endDate) {
        vector<shared_ptr<event>> result;
        auto startTime = stringToTimePoint(startDate);
        auto endTime = stringToTimePoint(endDate);

        for (const auto& [dateStr, events] : agendaByDate) {
            auto eventTime = stringToTimePoint(dateStr);
            if (eventTime >= startTime && eventTime <= endTime) {
                result.push_back(events.front());  // Assuming you want to add the first event of the day
            }
        }
        return result;
    }

    void displayAllEventsByDays() {
        if (agendaByDate.empty()) {
            cout << "❌ No events found.\n";
            return;
        }

        clearScreen();
        vector<string> days;

        // Collect all the dates
        for (const auto& [dateStr, events] : agendaByDate) {
            days.push_back(dateStr);
        }

        int i = 0;
        do {
            i = navigateelemnt2(days.size(), days);
            clearScreen();
            if (i != days.size() + 1) {
                displayByDay(days[i]);
                cout << "\n\n";
            }
        } while (i != days.size() + 1);
    }

    void displayByDay(const string& date) {
        vector<shared_ptr<event>> events = agendaByDate[date];
        if (events.empty()) {
            cout << "❌ No events found on " << date << ".\n";
            system("pause");
            return;
        }
        clearScreen();
        cout << "\n📅 Events on " << date << ":\n";
        int i = 0;
        do {
            i = navigateelemnt(events.size(), events);
            clearScreen();
            if (i != events.size() + 1) {
                displayEvent(events[i]);
    cout<<"\n\n";
    int v = navigatechoice1();
    if(v==0){
    modif(events[i]);
    }
    else if (v==1){
        remove(events[i]);
        i = events.size()+1;
    }
    system("pause");
    }
    }while(i!=events.size()+1);
    
}
void modif(shared_ptr<event> ev){
            switch(navigatechoice2(ev)){
            case 0:{
                cout << "Enter new title: ";
                cin >> ev->title;
            }
            case 1:{
                cout<<"choose a type"<<endl;
                removeFromAgendaByType(agendaByType, ev);
                Frequency::ChooseDec(1)->apply(ev);
                agendaByType[ev->type].push_back(ev);
                break;
            }
            case 2:{
                cout<<"Enter a new description: ";
                cin>> ev->description;
                break;
            }
            case 3:{
                cout<<"Choose a priority"<<endl;
                Frequency::ChooseDec(2)->apply(ev);
                if(ev->priority!=10){
                    priorityHeap.add(ev);
                }
                break;
            }
            case 4:{
                Frequency::ChooseDec(3)->apply(ev);
                break;
            }
            case 5:{
                cout<<"Enter a keyword: ";
                cin>> ev->keyword;
                if(!ev->keyword.empty()){
                    avl.add(ev);
                }
                else{
                    avl.remove(ev);
                }
                break;
            }
            case 6:{
                cout<<"Choose a frequency"<<endl;
                Frequency::ChooseDec(4)->apply(ev);
                break;
            }
        }
}
void displayByWeek(const string& startDate) {
auto start = stringToTimePoint(startDate);
time_t raw = system_clock::to_time_t(start);
tm* tm_start = localtime(&raw);

// Adjust tm_start to the previous Sunday
int dayOfWeek = tm_start->tm_wday;  // 0 = Sunday, 1 = Monday, ..., 6 = Saturday
if (dayOfWeek != 0) {  // Not Sunday
    tm_start->tm_mday -= dayOfWeek;  // Adjust to the previous Sunday
    mktime(tm_start);  // Normalize the date
}

// Now calculate the end date (next Saturday)
tm_start->tm_mday += 6;  // 7-day week
mktime(tm_start);         // Normalize the date

char buf[11];
strftime(buf, sizeof(buf), "%Y-%m-%d", tm_start);
string endDate = buf;

// Now get the events in the range
vector<shared_ptr<event>> events = filterEventsByRange(startDate, endDate);
    if(events.empty()) {
        cout << "❌ No events found between " << startDate << " and " << endDate << ".\n";
        system("pause");
        return;
    }
    clearScreen();
    cout << "\n📅 Events this week (" << startDate << " to " << endDate << "):\n";
    int i = 0;
    do{
    i = navigateelemnt(events.size(),events);
    clearScreen();
    if(i!= events.size()+1){
    displayEvent(events[i]);
    navigatechoice1();
    system("pause");
    }
    }while(i!=events.size()+1);
}


void displayByMonth(const string& monthPrefix) {
    cout << "\n📅 Events in " << monthPrefix << ":\n";
    vector<shared_ptr<event>> eventss;
     for (const auto& [date, events] : agendaByDate) {
        // Extract the month part of the date (first 7 characters "YYYY-MM")
        if (date.substr(0, 7) == monthPrefix) {
            // Display all events for this date
            for (const auto& event : events) {
             eventss.push_back(event);
            }
        }
    }
    if(eventss.empty()) {
    cout << "❌ No events found \n";
    system("pause");
    return;
    }
    clearScreen();
    int i = 0;
    do{
    i = navigateelemnt(eventss.size(),eventss);
    clearScreen();
    if(i!= eventss.size()+1){
    displayEvent(eventss[i]);
    navigatechoice1();
    system("pause");
    }
    }while(i!=eventss.size()+1);
}
void displayTop(){
   Heap copy = priorityHeap;
   vector <shared_ptr<event>> prio = priorityHeap.getSortedByPriorityFromCopy(&copy);
    if(prio.empty()) {
        cout << "❌ No events found\n";
        system("pause");
        return;
    }
    clearScreen();
    int i = 0;
    do{
    i = navigateelemnt(prio.size(),prio);
    clearScreen();
    if(i!= prio.size()+1){
    displayEvent(prio[i]);
    int v = navigatechoice1();
    if(v==0){
    modif(prio[i]);
    }
    else if (v==1){
        remove(prio[i]);
        i = prio.size()+1;
    }
    system("pause");
    }
    }while(i!=prio.size()+1);
}
void displayfav(){
    vector<shared_ptr<event>> favor;
    for(shared_ptr<event> i : recentEvents){
        favor.push_back(i);
    }
        if(favor.empty()) {
        cout << "❌ No events found\n";
        system("pause");
        return;
    }
    clearScreen();
    int i = 0;
    do{
    i = navigateelemnt(favor.size(),favor);
    clearScreen();
    if(i!= favor.size()+1){
    displayEvent(favor[i]);
   int v = navigatechoice1();
    if(v==0){
    modif(favor[i]);
    }
    else if (v==1){
        remove(favor[i]);
        i = favor.size()+1;
    }
    system("pause");
    }
    }while(i!=favor.size()+1);
}
    void display() override {
    string date;
    int i;
    do{
    i = navigateChoice();
    switch (i) {
        case 0:
            cout << "Enter date (YYYY-MM-DD): ";
            cin >> date;
            clearScreen();
            displayByDay(date);
            break;
        case 1:
            cout << "Enter start date of week (YYYY-MM-DD): ";
            cin >> date;
            clearScreen();
            displayByWeek(date);
            break;
        case 2:
            cout << "Enter month (YYYY-MM): ";
            cin >> date;
            clearScreen();
            displayByMonth(date);
            break;
        case 3:
            clearScreen();
            displayAllEventsByDays();
             break;
        case 4:
            clearScreen();
            displayTop();
         break;
        case 5:
            clearScreen();
            displayfav();
         break;
        default:
            cout << "❌ Invalid choice.\n";
    }}while (i!=6);
    }
    vector<shared_ptr<event>> getFavEvents() override {
        vector<shared_ptr<event>> result;
        for( auto& elements : recentEvents){
            result.push_back(elements);
        }
        return result;
    }
    std::vector<std::shared_ptr<event>> getAllEvents() override {
    std::vector<std::shared_ptr<event>> allEvents;
    for (const auto& [date, eventList] : agendaByDate) {
        allEvents.insert(allEvents.end(), eventList.begin(), eventList.end());
    }
    return allEvents;
}
};
