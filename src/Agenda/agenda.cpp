#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;
class Agenda {

public:
    static int addCount;
    static int removeCount;
    static int searchCount; // Tracking searches as well

    // Static methods to update the counts
    static void addItem() {
        addCount++;
    }

    static void removeItem() {
        removeCount++;
    }

    static void searchItem() {
        searchCount++;
    }

    // Static getter methods to retrieve the counts
    static int getAddCount() {
        return addCount;
    }

    static int getRemoveCount() {
        return removeCount;
    }

    static int getSearchCount() {
        return searchCount;
    }

    
};

int Agenda::addCount = 0;
int Agenda::removeCount = 0;
int Agenda::searchCount = 0;