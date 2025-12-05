#ifndef DATA_STRUCTURE_S_H
#define DATA_STRUCTURE_S_H

#include "../Utils/inputdata.h"
#include "event.h"

class DataStructureS {
public:
    virtual vector<shared_ptr<event>> getAllEvents() = 0;
    virtual vector<shared_ptr<event>> getFavEvents() = 0;
    virtual void add(shared_ptr<event> ev) = 0;
    virtual void remove(shared_ptr<event> ev) = 0;
    virtual void display() = 0;
    virtual shared_ptr<event> search(shared_ptr<event> ev) = 0;

    virtual ~DataStructureS() = default;
};

#endif
