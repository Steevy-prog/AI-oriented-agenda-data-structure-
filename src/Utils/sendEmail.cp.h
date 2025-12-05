#include <iostream>
#include <cstdlib> // for system()
#include <string>

void sendBirthdayNotification(const std::string& name) {
    std::string subject = "Birthday Alert! 🎉";
    std::string body = "🎂 It's " + name + "'s birthday today!";
    std::string command = "python3 send_mail.py \"" + subject + "\" \"" + body + "\"";

    int result = system(command.c_str());
    if (result == 0) {
        std::cout << "✅ Notification triggered for " << name << ".\n";
    } else {
        std::cerr << "❌ Failed to trigger notification.\n";
    }
}

int main() {
    std::string birthdayPerson = "Alice";  // Example
    sendBirthdayNotification(birthdayPerson);
    return 0;
}