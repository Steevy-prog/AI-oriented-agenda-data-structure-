#include<iostream>
#include"sendEmail.cpp"
#include"../Data_structures/event.h"
#include"../Data_structures/Data_structureS.h"
#include <thread>   // for std::this_thread::sleep_for
#include <chrono>   // for std::chrono

void checkFavoriteNotifications(shared_ptr<DataStructureS> data) {
while (true) {
    vector<shared_ptr<event>> allEvents = data->getFavEvents();
    for (auto& ev : allEvents) {
        if (isEventWithin10Minutes(ev) && !ev->notified) {
            sendEmail(ev->title, ev->date, ev->heure, ev->description);
            ev->notified = true;  // Mark as notified
        }
    }
    std::this_thread::sleep_for(std::chrono::seconds(60));
}

}