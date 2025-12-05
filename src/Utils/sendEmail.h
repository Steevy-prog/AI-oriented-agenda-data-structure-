#include <iostream>
std::string subject = "Reminder";
std::string body = "You have an upcoming birthday!";
std::string command = "python3 send_mail.py \"" + subject + "\" \"" + body + "\"";
system(command.c_str());
