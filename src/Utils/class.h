#include<iostream>
#include<set>

using namespace std;
class statemanager;

class State {
public:
    virtual void doit(statemanager* state) = 0;
    virtual ~State() {}
};

// Concrete State Classes
class menu : public State {
public:
    void doit(statemanager* state) override;
};

class adding : public State {
public:
    void doit(statemanager* state) override;
};

class displaying : public State {
public:
    void doit(statemanager* state) override;
};
class searching : public State {
public:
    void doit(statemanager* state) override;
};
class organizing : public State {
public:
    void doit(statemanager* state) override;
};