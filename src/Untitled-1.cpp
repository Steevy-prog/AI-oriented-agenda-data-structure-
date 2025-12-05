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

// Notification logic
class NotificationManager {
public:
    void sendNotification(const event& ev) {
        // Logic to send notification (mocked as print statement)
        cout << "🔔 Reminder: " << ev.title << " is happening today!" << endl;
    }

    // Check if an event should be notified today
    void checkNotifications(const vector<event>& events) {
        system_clock::time_point today = system_clock::now();
        time_t raw_today = system_clock::to_time_t(today);
        tm* tm_today = localtime(&raw_today);
        string todayStr = to_string(1900 + tm_today->tm_year) + "-" +
                          to_string(1 + tm_today->tm_mon) + "-" +
                          to_string(tm_today->tm_mday);

        for (const event& ev : events) {
            system_clock::time_point eventDate = stringToTimePoint(ev.date);
            time_t raw_event = system_clock::to_time_t(eventDate);
            tm* tm_event = localtime(&raw_event);
            string eventStr = to_string(1900 + tm_event->tm_year) + "-" +
                              to_string(1 + tm_event->tm_mon) + "-" +
                              to_string(tm_event->tm_mday);

            // If it's a birthday, send yearly notification regardless of frequency
            if (ev.type == "birthday" && eventStr == todayStr) {
                sendNotification(ev);
            }

            // Handle frequency-based events (daily, weekly, monthly)
            else if (ev.frequency == "daily" && eventStr == todayStr) {
                sendNotification(ev);
            }
            else if (ev.frequency == "weekly") {
                // Check if today is the same weekday as the event
                if (tm_today->tm_wday == tm_event->tm_wday) {
                    sendNotification(ev);
                }
            }
            else if (ev.frequency == "monthly") {
                // Check if today is the same day of the month as the event
                if (tm_today->tm_mday == tm_event->tm_mday) {
                    sendNotification(ev);
                }
            }
            else if (ev.frequency == "yearly" && eventStr == todayStr) {
                sendNotification(ev);
            }
        }
    }
};