#include <iostream>
#include <unordered_map>
#include <vector>
#include <regex>
#include <algorithm>
#include "../Utils/menu.h"
#include "../Utils/additional.h"
#include "Data_StructureS.h"

using namespace std;


class LightAgenda : public DataStructureS {
private:
    // Using vector instead of unordered_set for eventsByType and eventsByDate
    unordered_map<string, shared_ptr<event>> eventsByKeyword;  // Mapping keyword to a single event (first match)
    unordered_map<string, vector<shared_ptr<event>>> eventsByType;  // Mapping event type to vector of events
    unordered_map<string, vector<shared_ptr<event>>> eventsByDate; // Mapping date to vector of events

public:
    // Add event to the hashmaps (consolidated approach)
    void add(shared_ptr<event> ev) override {
        eventsByKeyword[ev->keyword] = ev;  // Assuming unique keywords

        // Check if event type already exists in vector, if not, add it
        auto& typeVector = eventsByType[ev->type];
        if (find(typeVector.begin(), typeVector.end(), ev) == typeVector.end()) {
            typeVector.push_back(ev);
        }

        // Check if event date already exists in vector, if not, add it
        auto& dateVector = eventsByDate[ev->date];
        if (find(dateVector.begin(), dateVector.end(), ev) == dateVector.end()) {
            dateVector.push_back(ev);
        }
    }
void removeFromAgendaByType(shared_ptr<event> ev) {
    // Find the vector corresponding to the event type
    auto it = eventsByType.find(ev->type);
    if (it != eventsByType.end()) {
        auto& typeVector = it->second;

        // Remove the event with matching title from the vector
        auto itEvent = find(typeVector.begin(), typeVector.end(), ev);
        if (itEvent != typeVector.end()) {
            typeVector.erase(itEvent);  // Properly erase the event
        }

        // Clean up the type key if the vector becomes empty
        if (typeVector.empty()) {
            eventsByType.erase(it);
        }
    }
}
    // Remove event from hashmaps (consolidated approach)
void remove(shared_ptr<event> ev) override {
    // Remove from eventsByKeyword
    eventsByKeyword.erase(ev->keyword);

    // Remove from eventsByType (using vector)
    auto& typeVector = eventsByType[ev->type];
    auto itType = find(typeVector.begin(), typeVector.end(), ev);
    if (itType != typeVector.end()) {
        typeVector.erase(itType);  // Properly erase the event from the vector
    }

    // Remove from eventsByDate (using vector)
    auto& dateVector = eventsByDate[ev->date];
    auto itDate = find(dateVector.begin(), dateVector.end(), ev);
    if (itDate != dateVector.end()) {
        dateVector.erase(itDate);  // Properly erase the event from the vector
    }
}

    // Search for an event based on keyword or type
    shared_ptr<event> search(shared_ptr<event> ev) override {
        // Search by keyword
        if (eventsByKeyword.count(ev->keyword)) {
            clearScreen();
            displayEvent(eventsByKeyword[ev->keyword]); 
            return ev;
        }
        // If keyword not found, search by type and title using regex for case-insensitive search
        regex titleRegex(ev->title, regex_constants::icase);

        // Search in ByType map (using vector to store events)
        if (!ev->type.empty() && eventsByType.count(ev->type)) {
            for (auto& e : eventsByType[ev->type]) {
                if (regex_search(e->title, titleRegex)) {
                    clearScreen();
                    displayEvent(e);
                    return e;
                }
            }
        }

        // Search in ByDate map
        if (!ev->date.empty() && eventsByDate.count(ev->date)) {
            for (auto& e : eventsByDate[ev->date]) {
                if (regex_search(e->title, titleRegex)) {
                    clearScreen();
                    displayEvent(e);
                    return e;
                }
            }
        }

        // If nothing found, return nullptr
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

    // Filter events by date range
    vector<shared_ptr<event>> filterEventsByRange(const string& startDate, const string& endDate) {
        vector<shared_ptr<event>> result;
        for (auto& [date, events] : eventsByDate) {
            if (date >= startDate && date <= endDate) {
                result.insert(result.end(), events.begin(), events.end());
            }
        }
        return result;
    }

    // Display events for a specific day
    void displayByDay(const string& date) {
        auto events = eventsByDate[date];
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
                cout << "\n\n";
                int v = navigatechoice1();
                if (v == 0) {
                modif(events[i]);
                } else if (v == 1) {
                    remove(events[i]);
                    i = events.size() + 1;
                }
                system("pause");
            }
        } while (i != events.size() + 1);
    }

    // Display events for a specific week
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
        auto events = filterEventsByRange(startDate, endDate);
        if (events.empty()) {
            cout << "❌ No events found between " << startDate << " and " << endDate << ".\n";
            system("pause");
            return;
        }
        clearScreen();
        cout << "\n📅 Events this week (" << startDate << " to " << endDate << "):\n";
        int i = 0;
        do {
            i = navigateelemnt(events.size(), events);
            clearScreen();
            if (i != events.size() + 1) {
                displayEvent(events[i]);
                navigatechoice1();
                system("pause");
            }
        } while (i != events.size() + 1);
    }

    // Display events for a specific month
    void displayByMonth(const string& prefix) {
        cout << "\n📅 Events in " << prefix << ":k\n";
        vector<shared_ptr<event>> eventss;
        for (const auto& [date, events] : eventsByDate) {
            if (date.substr(0, 7) == prefix) {
                // Display all events for this date
                eventss.insert(eventss.end(), events.begin(), events.end());
            }
        }
        if (eventss.empty()) {
            cout << "❌ No events found \n";
            system("pause");
            return;
        }
        clearScreen();
        int i = 0;
        do {
            i = navigateelemnt(eventss.size(), eventss);
            clearScreen();
            if (i != eventss.size() + 1) {
                displayEvent(eventss[i]);
                navigatechoice1();
                system("pause");
            }
        } while (i != eventss.size() + 1);
    }

    // Display all events
    void displayAllEventsByDays() {
        if (eventsByDate.empty()) {
            cout << "❌ No events found.\n";
            return;
        }

        clearScreen();
        vector<string> days;

        // Collect all the dates
        for (const auto& [dateStr, events] : eventsByDate) {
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
    void modif(shared_ptr<event> ev){
                            switch (navigatechoice2(ev)) {
                        case 0:
                            cout << "Enter new title: ";
                            cin >> ev->title;
                            break;
                        case 1:
                            cout << "Choose a type\n";
                            removeFromAgendaByType(ev);
                            Frequency::ChooseDec(1)->apply(ev);
                            eventsByType[ev->type].push_back(ev);
                            break;
                        case 2:
                            cout << "Enter a new description: ";
                            cin >> ev->description;
                            break;
                        case 3:
                            cout << "Choose a priority\n";
                            Frequency::ChooseDec(2)->apply(ev);
                            break;
                        case 4:
                            Frequency::ChooseDec(3)->apply(ev);
                            break;
                        case 5:
                            cout << "Enter a keyword: ";
                            cin >> ev->keyword;
                            if (!ev->keyword.empty()) {
                                eventsByKeyword[ev->keyword] = ev;
                            } else {
                                eventsByKeyword.erase(ev->keyword);
                            }
                            break;
                        case 6:
                            cout << "Choose a frequency\n";
                            Frequency::ChooseDec(4)->apply(ev);
                            break;
                    }
    }
    // Display the prioritized events
    void displayTop() {
        vector<shared_ptr<event>> prio;
        for (const auto& [date, events] : eventsByDate) {
            for (const auto& e : events) {
                if (e->priority != 10) {
                    prio.push_back(e);
                }
            }
        }
        if (prio.empty()) {
            cout << "❌ No events to display."<<endl;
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
        system("pause");
    }
    void displayfav(){
    vector<shared_ptr<event>> favorites;
    
    // First loop: iterate over each date in the map
    for (const auto& [date, eventList] : eventsByDate) {
        // Second loop: iterate over the vector of events for that date
        for (const auto& ev : eventList) {
            if (ev->fav) {
                favorites.push_back(ev);
            }
        }
    }
    if(favorites.empty()){
        cout<<"No events found "<<endl;
        system("pause");
        return;
    }
    clearScreen();
    int i = 0;
    do{
    i = navigateelemnt(favorites.size(),favorites);
    clearScreen();
    if(i!= favorites.size()+1){
    displayEvent(favorites[i]);
    int v = navigatechoice1();
        if(v==0){
    modif(favorites[i]);
    }
    else if (v==1){
        remove(favorites[i]);
        i = favorites.size()+1;
    }
    system("pause");
    }
    }while(i!=favorites.size()+1);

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
    vector<shared_ptr<event>> favorites;
    
    // First loop: iterate over each date in the map
    for (const auto& [date, eventList] : eventsByDate) {
        // Second loop: iterate over the vector of events for that date
        for (const auto& ev : eventList) {
            if (ev->fav) {
                favorites.push_back(ev);
            }
        }
    }
        return favorites;
    }

    std::vector<std::shared_ptr<event>> getAllEvents() override {
    std::vector<std::shared_ptr<event>> allEvents;
    for (const auto& [date, eventList] : eventsByDate) {
        allEvents.insert(allEvents.end(), eventList.begin(), eventList.end());
    }
    return allEvents;
}
};

