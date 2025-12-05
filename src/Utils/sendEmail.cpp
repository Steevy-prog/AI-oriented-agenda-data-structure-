#include <iostream>
#include <cstdlib> // for system()
#include <string>

void sendEmail(const string& title, const string& date, const string& time, const string& description) {
    // Path to the Python script
    string scriptPath = "./Utils/another1.py";  // make sure this file exists in working directory

    // Escape arguments for shell
    auto escape = [](const string& arg) -> string {
        string escaped = "\"";
        for (char c : arg) {
            if (c == '"') escaped += '\\';
            escaped += c;
        }
        escaped += "\"";
        return escaped;
    };

    // Construct command
    ostringstream cmd;
    cmd << "python3 " << scriptPath << " "
        << escape(title) << " "
        << escape(date) << " "
        << escape(time) << " "
        << escape(description);

    // Execute the command
    system(cmd.str().c_str());

}
