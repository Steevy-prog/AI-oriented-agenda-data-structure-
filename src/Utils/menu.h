#ifndef MENU_H
#define MENU_H

// Include C++ headers first
#include <iostream>
#include <cstdlib>
#include <conio.h> // For _getch()
#include "../Data_structures/event.h"

// Windows wrapper to avoid 'byte' conflict
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h> // For HANDLE, SetConsoleTextAttribute, etc.
#endif

// Avoid 'using namespace std' in headers
using std::cout;
using std::printf;
using std::vector;
using std::string;
using std::unique_ptr;

// Clear the screen for cross-platform compatibility
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Set the console text color (Windows-only)
#ifdef _WIN32
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}
#else
// Dummy function for non-Windows systems
void setColor(int) {}
#endif

// Show a welcoming screen with a clear layout
void showWelcome() {
    clearScreen();
    cout << R"(
  ╔══════════════════════════════════════╗
  ║         🗓️  WELCOME TO FUTURAM        ║
  ╠══════════════════════════════════════╣
       Organize. Prioritize. Simplify.   
  ╚══════════════════════════════════════╝
    )" << "\n";
}

// Show the main menu with the selected option highlighted
void showMenu(int selected) {
    const vector<string> options = {
        "📅 Add New Event",
        "🔍 Search Event",
        "📊 Events",
        "❌ Exit"
    };

    clearScreen();
    printf("   ╔════════════════════════════════════╗\n");
    printf("   ║            MAIN MENU               ║\n");
    printf("   ╠════════════════════════════════════╣\n");

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("   ║ %-32s <-\n", options[i].c_str());
            setColor(7); // Reset to default color
        } else {
            printf("   ║ %-32s\n", options[i].c_str());
        }
    }
    printf("   ╚════════════════════════════════════╝\n");
}

void showchoice(int selected) {
    const vector<string> options = {
        "📗  Daily Events",
        "📕  Weekly Events",
        "📘  Monthly Events",
        "📚  All Events",
        "🏅  Top Events",
        "⭐  Favorite Events",
        "❌  Exit"
    };

    clearScreen();
    printf("╔════════════════════════════════════╗\n");
    printf("║            CHOOSE ONE              ║\n");
    printf("╠════════════════════════════════════╣\n");

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("║ %-32s <-\n", options[i].c_str());
            setColor(7); // Reset to default color
        } else {
            printf("║ %-32s\n", options[i].c_str());
        }
    }
    printf("╚════════════════════════════════════╝\n");
}

// Generic choice menu (reusable for other menus)
void showChoiceMenu(int selected, const vector<shared_ptr<event>>& options) {
    clearScreen();
    printf("╔════════════════════════════════════╗\n");
    printf("║            %10s              ║\n", options[0]->date.c_str());
    printf("╠════════════════════════════════════╣\n");

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("║ %-32s <-\n", options[i]->title.c_str());
            setColor(7); // Reset to default color
        } else {
            printf("║ %-32s\n", options[i]->title.c_str());
        }
    }
    printf("╚════════════════════════════════════╝\n");
}

void showChoiceMenu2(int selected, const vector<string>& options) {
    clearScreen();

    printf("╔════════════════════════════════════╗\n");
    printf("║             CHOOSE ONE             ║\n");
    printf("╠════════════════════════════════════╣\n");

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("║ %-32s <-\n", options[i].c_str());
            setColor(7); // Reset to default color
        } else {
            printf("║ %-32s\n", options[i].c_str());
        }
    }
    printf("╚════════════════════════════════════╝\n");
}
void showChoice2(int selected, shared_ptr<event>& ev) {
    clearScreen();
    cout << "What do you want to modify?\n";
    
    vector<string> options = {
        "Titre", "Type", "Description", "Priorité"
    };
    options.push_back(ev->fav ? "❌ Remove from favorites" : "⭐ Add to favorites");
    options.push_back(ev->keyword.empty() ? "🔍 Add keyword" : "❌ Remove keyword");
    options.push_back(ev->frequency.empty() ? "🔄 Add frequency" : "❌ Remove frequency");
    options.push_back("❌ Exit");

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("  %-32s <-\n", options[i].c_str());
            setColor(7); // Reset to default color
        } else {
            printf("  %-32s\n", options[i].c_str());
        }
    }
}

void showChoice1(int selected) {
    cout << "\033[F\033[2K"; // Move cursor up 1 line and clear
    cout << "\033[F\033[2K";
    cout << "\033[F\033[2K";

    const vector<string> options = {
        "🛠️  Modify", "🗑️  Delete", "❌  Exit"
    };

    for (int i = 0; i < options.size(); i++) {
        if (i == selected) {
            setColor(10); // Green for selected
            printf("  %-32s <-\n", options[i].c_str());
            setColor(7); // Reset to default color
        } else {
            printf("  %-32s\n", options[i].c_str());
        }
    }
}

// Main navigation function
int navigate() {
    int selected = 0;
    char ch;

    while (true) {
        showMenu(selected);
        ch = _getch();

        if (ch == 72) { // Up arrow
            selected = (selected - 1 + 4) % 4;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % 4;
        } else if (ch == 13) { // Enter
            switch (selected) {
                case 0: return 0;
                case 1: return 1;
                case 2: return 2;
                case 3: return 3;
            }
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}

int navigateChoice() {
    int selected = 0;
    char ch;

    while (true) {
        showchoice(selected);
        ch = _getch();

        if (ch == 72) { // Up arrow
            selected = (selected - 1 + 7) % 7;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % 7;
        } else if (ch == 13) { // Enter
            return selected;
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}

int navigatechoice1() {
    int selected = 0;
    char ch;

    while (true) {
        showChoice1(selected);
        ch = _getch();

        if (ch == 72) { // Up arrow
            selected = (selected - 1 + 3) % 3;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % 3;
        } else if (ch == 13) { // Enter
            return selected;
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}

int navigatechoice2(shared_ptr<event> ev) {
    int selected = 0;
    char ch;

    while (true) {
        showChoice2(selected, ev);
        ch = _getch();

        if (ch == 72) { // Up arrow
            selected = (selected - 1 + 8) % 8;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % 8;
        } else if (ch == 13) { // Enter
            return selected;
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}

int navigateelemnt(int size, vector<shared_ptr<event>>& options) {
    int selected = 0;
    char ch;

    while (true) {
        showChoiceMenu(selected, options);
        ch = _getch();

        if (ch == 72) { // Up arrow
            selected = (selected - 1 + size) % size;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % size;
        } else if (ch == 27) { // Escape
            return options.size() + 1;
        } else if (ch == 13) { // Enter
            return selected;
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}

int navigateelemnt2(int size, vector<string>& options) {
    int selected = 0;
    char ch;

    while (true) {
        showChoiceMenu2(selected, options);
        ch = _getch();
        if (ch == 72) { // Up arrow
            selected = (selected - 1 + size) % size;
        } else if (ch == 80) { // Down arrow
            selected = (selected + 1) % size;
        } else if (ch == 27) { // Escape
            return options.size() + 1;
        } else if (ch == 13) { // Enter
            return selected;
#ifdef _WIN32
            system("pause");
#endif
        }
    }
    return -1;
}
#endif
