#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <chrono>
#include <memory>
#include <cctype> // For character checks

using namespace std;
using namespace std::chrono;

struct event {
    int priority;
    string title;
    string date;
    string heure;
    string type;
    string description;
    string keyword;
    string frequency;
    bool fav;
    bool notified;

    // Default constructor
    event() : frequency(""),keyword(""),priority(10), fav(false), notified(false) {}

    // Constructor with title, date, and time
    event(string title, string date, string heure)
        : title(title), date(date), heure(heure), priority(10), fav(false), notified(false), frequency(""),keyword(""){}

    // Constructor with title, date, time, and description
    event(string title, string date, string heure, string description)
        : title(title), date(date), heure(heure), description(description), priority(10), fav(false), notified(false),frequency(""),keyword("") {}

    // Constructor with title, date, time, description, type, and priority
    event(string title, string date, string heure, string description, string type, int priority)
        : title(title), date(date), heure(heure), description(description), priority(priority), type(type), fav(false), notified(false), frequency(""),keyword(""){}
event(const std::shared_ptr<event>& other) {
}
    // Destructor
    ~event() = default;
};

// Function to print wrapped description
void printWrappedDescription(const string& text, int width) {
    int wrapWidth = width;
    size_t pos = 0;

    while (pos < text.length()) {
        size_t next = text.find_last_of(" ", pos + wrapWidth);
        if (next == string::npos || next <= pos) next = pos + wrapWidth;
        if (next > text.length()) next = text.length();

        cout << text.substr(pos, next - pos) << endl;
        pos = (text[next] == ' ') ? next + 1 : next;
    }
}

// Function to display event
void displayEvent(const shared_ptr<event>& ev, int width = 45) {
    string separator(width, '-');

    cout << separator << endl;
    cout << setw((width + ev->title.length() + 6) / 2) << right << "📌 " + ev->title + " 📌" << endl;
    cout << separator << endl;

    cout << "Date: " << ev->date << endl;
    cout << "Time: " << ev->heure << endl;
    cout << "Type: " << ev->type << endl;
    cout << separator << endl;

    cout << "Description:" << endl;
    printWrappedDescription(ev->description, width);
    cout << separator << endl << endl;
    cout<<endl;
    cout<<endl;
    cout<<endl;
}

// Function to clear screen
void clearScreens() {
    // Clears the screen (works in most terminal emulators)
    std::cout << "\033[2J\033[1;1H";
}

// Function to draw boxed input prompt
void drawBoxedInput(const string& label) {
    cout << "╔════════════════════════════════════╗" << endl;
    cout << "║ " << label << ": ";
}

// Function to add a new event
// Function to add a new event
shared_ptr<event> addEvent() {
    shared_ptr<event> newEvent = make_shared<event>();

    cout << "╔════════════════════════════════════╗\n";
    cout << "║        📅 ADD NEW EVENT 📅         ║\n";
    cout << "╚════════════════════════════════════╝\n";

    drawBoxedInput("Title");
    getline(cin >> ws, newEvent->title);
    cout << "╚════════════════════════════════════╝\n";

    std::tm full_tm = {};

    // Get valid date input (DD-MM-YYYY)
    while (true) {
        drawBoxedInput("Date (YYYY-MM-DD)");
        cin >> newEvent->date;

        std::istringstream ss(newEvent->date);
        ss >> std::get_time(&full_tm, "%Y-%m-%d");

        if (ss.fail()) {
            cerr << "❌ Format invalide. Utilisez YYYY-MM-DD.\n";
            system("pause");
            cout << "\033[F\033[2K\033[F\033[2K\033[F\033[2K\033[F\033[2K";
            continue;
        }
            // Normalize time to midnight for comparison
    full_tm.tm_hour = 0;
    full_tm.tm_min = 0;
    full_tm.tm_sec = 0;
    std::time_t inputDate = std::mktime(&full_tm);

    // Get current date and reset time to midnight
    std::time_t now = std::time(nullptr);
    std::tm* todayTm = std::localtime(&now);
    todayTm->tm_hour = 0;
    todayTm->tm_min = 0;
    todayTm->tm_sec = 0;
    std::time_t today = std::mktime(todayTm);

    if (inputDate < today) {
        std::cerr << "⏱️ La date est déjà passée. Entrez une date d'aujourd'hui ou future.\n";
        system("pause");
        cout << "\033[F\033[2K\033[F\033[2K\033[F\033[2K\033[F\033[2K";
        continue;
    }
        break;
    }
    cout << "╚════════════════════════════════════╝\n";

    // Get valid time input (HH:MM)
    while (true) {
        drawBoxedInput("Heure (HH:MM)");
        cin >> newEvent->heure;

        std::istringstream ss(newEvent->heure);
        ss >> std::get_time(&full_tm, "%H:%M");

        if (ss.fail()) {
            cerr << "❌ Format invalide. Utilisez HH:MM.\n";
            system("pause");
            cout << "\033[F\033[2K\033[F\033[2K\033[F\033[2K\033[F\033[2K";
            continue;
        }

        std::time_t event_time = std::mktime(&full_tm);
        std::time_t now = std::time(nullptr);

        if (event_time == -1 || difftime(event_time, now) < 0) {
            cerr << "⏱️ L'heure est déjà passée. Réessayez.\n";
            system("pause");
            cout << "\033[F\033[2K\033[F\033[2K\033[F\033[2K\033[F\033[2K";
            continue;
        }

        break;
    }
    cout << "╚════════════════════════════════════╝\n";

    drawBoxedInput("Description");
    getline(cin >> ws, newEvent->description);
    cout << "╚════════════════════════════════════╝\n";

    // Ask if the event should be favorited
    char favChoice;
    cout << "Do you want to mark this event as a favorite? (y/n): ";
    cin >> favChoice;
    newEvent->fav = true;

    cout << "\n✅ Event created successfully!\n";
    system("pause");

    return newEvent;
}


// Function to convert string date and time to time_point
system_clock::time_point stringToTimePoint(const string& date, const string& time) {
    string dateTime = date + " " + time;
    std::tm tm_time = {};
    std::istringstream ss(dateTime);
    ss >> std::get_time(&tm_time, "%Y-%m-%d %H:%M");

    if (ss.fail()) {
        cerr << "❌ Failed to parse datetime: " << dateTime << endl;
        return system_clock::now(); // fallback
    }

    std::time_t time_since_epoch = std::mktime(&tm_time);
    return system_clock::from_time_t(time_since_epoch);
}

// Function to check if the event is within 10 minutes
bool isEventWithin10Minutes(const shared_ptr<event>& ev) {
    if (!ev->fav || ev->notified) {
        return false;
    }

    auto now = chrono::system_clock::now();
    auto eventTime = stringToTimePoint(ev->date, ev->heure);

    auto duration = chrono::duration_cast<chrono::minutes>(eventTime - now);

    return duration.count() >= 0 && duration.count() <= 10;
}

#endif
