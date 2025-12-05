#pragma once
#include "../Utils/json.hpp"
#include"../Data_structures/event.h"
using json = nlohmann::json;
#include <iostream>
#include <fstream>
#include<memory>
using namespace std;
// Declare, not define
extern json j;

class DataManager{
    
public:

static void inputinfo(const std::vector<std::shared_ptr<event>>& allEvents) {
    json newData;

    for (const auto& ev : allEvents) {
        json user = {
            {"priority", ev->priority},
            {"Title", ev->title},
            {"date", ev->date},
            {"time", ev->heure},
            {"type", ev->type},
            {"Description", ev->description},
            {"Keyword", ev->keyword},
            {"Frequency", ev->frequency},
            {"Fav", ev->fav},
            {"Notified", ev->notified},
        };

        newData["events"][ev->title] = user;
    }

    // Overwrite the JSON file
    std::ofstream outFile("DB.json", std::ios::out | std::ios::trunc);
    if (outFile.is_open()) {
        outFile << newData.dump(4);
        outFile.close();
    } else {
        std::cerr << "Error opening DB.json for writing!" << std::endl;
    }
}


static void retreiveEvents(shared_ptr<DataStructureS> ds) {
    ifstream input("DB.json");

    if (!input) {
        cerr << "❌ Could not open file!\n";
        return;
    }

    json data;
    input >> data;

    if (data.contains("events")) {
        for (auto& [key, evente] : data["events"].items()) {
        shared_ptr<event> ev = make_shared<event>(
            evente["Title"].get<string>(),
            evente["date"].get<string>(),
            evente["time"].get<string>(),
            evente["Description"].get<string>(),
            evente["type"].get<string>(),
            evente["priority"].get<int>()
        );
        ev->keyword = evente["Keyword"].get<string>();
        ev->frequency = evente["Frequency"].get<string>();
        ev->fav = evente["Fav"].get<bool>();
        ev->notified = evente["Notified"].get<bool>();
        ds->add(ev);
        }
    } else {
        cout << "⚠️ No events found.\n";
    }
}
static void updateJsonField(json& j, const std::string& eventName,
                     const std::string& key, const nlohmann::json& newValue) {
    // Check if the "events" and the specific event exist
    if (j.contains("events") && j["events"].contains(eventName)) {
        // Update the specified key for the given event
        j["events"][eventName][key] = newValue;

        // Print the updated JSON for confirmation
        std::cout << "Updated JSON:\n" << j.dump(4) << std::endl;
    } else {
        std::cerr << "Error: Event or key not found in the JSON structure." << std::endl;
    }
}
static void update(const string& filePath, const string& key, const string& newValue) {
    // Step 1: Open the existing JSON file
    std::ifstream inputFile(filePath);
    
    // Check if the file exists and is openable
    if (!inputFile.is_open()) {
        std::cerr << "Error opening the file for reading!\n";
        return;
    }

    // Step 2: Parse the JSON content
    json jsonData;
    inputFile >> jsonData;

    // Close the input file after reading
    inputFile.close();

    // Step 3: Modify the JSON object
    jsonData[key] = newValue;  // Update the value for the given key (or add the key-value pair if it doesn't exist)

    // Step 4: Open the file again for writing
    std::ofstream outputFile(filePath);
    
    // Check if the file is openable for writing
    if (!outputFile.is_open()) {
        std::cerr << "Error opening the file for writing!\n";
        return;
    }

    // Step 5: Write the modified JSON object back to the file
    outputFile << std::setw(4) << jsonData << std::endl;

    // Close the output file
    outputFile.close();

    std::cout << "JSON file updated successfully.\n";
}
};
