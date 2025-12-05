#ifndef ADDI_H
#define ADDI_H

#include<memory>
#include"menu.h"
#include"../Data_structures/event.h"
class IEventDecorator {
public:
    virtual void apply(shared_ptr<event>& ev) = 0;
    virtual ~IEventDecorator() = default;
};
class TypeDecorator : public IEventDecorator {
    string type;
    vector<string> types = {"Birthday", "Meeting", "Anniversary", "Reminder", "Other","Family"};
public:
    
    void apply(shared_ptr<event>& ev) override {
        ev->type = types[navigateelemnt2(types.size(),types)];
    }
};
class PriorityDecorator : public IEventDecorator {
    vector<string> priorities = {"Very Important", "Important", "Normal"};
public:
    
    void apply(shared_ptr<event>& ev) override {
         switch(navigateelemnt2(priorities.size(),priorities)){
            case 0:
                ev->priority = 0;
                break;
            case 1:
                ev->priority = 5;
                break;
            case 2:
                ev->priority = 10;
                break;
            default:
            break;
    }
}};
class DailyDecorator : public IEventDecorator {
public:
    void apply(shared_ptr<event>& ev) override {
        ev->frequency = "Daily";
    }
};

class WeeklyDecorator : public IEventDecorator {
public:
    void apply(shared_ptr<event>& ev) override {
        ev->frequency = "Weekly";
    }
};

class MonthlyDecorator : public IEventDecorator {
public:
    void apply(shared_ptr<event>& ev) override {
        ev->frequency = "Monthly";
    }
};

class YearlyDecorator : public IEventDecorator {
public:
    void apply(shared_ptr<event>& ev) override {
        ev->frequency = "Yearly";
    }
};

class FavoriteDecorator : public IEventDecorator {
public:
        void apply(shared_ptr<event>& ev) override {
        ev->fav = ev->fav ? false : true;
    }
};
class choosefreque{
public:
static unique_ptr<IEventDecorator> Choosefre(int i){
         switch(i){
            case 0:
              return make_unique<DailyDecorator>();
            case 1:
                return make_unique<WeeklyDecorator>();
            case 2:
                return make_unique<MonthlyDecorator>();
            case 3:
                return make_unique<YearlyDecorator>();
                default:
                return nullptr;
         }
}
};
    static vector<string> reps={"Daily", "Weekly", "Monthly", "Yearly"};
class Frequency {
    private:
        IEventDecorator* decorator;
    public:
        static unique_ptr<IEventDecorator> ChooseDec(int i){
        switch(i){
            case 1:
                return make_unique<TypeDecorator>();
            case 2:
                return make_unique<PriorityDecorator>();
            case 3:
                return make_unique<FavoriteDecorator>();
            case 4:
                cout<<"Choose a frequency"<<endl;
                return choosefreque::Choosefre(navigateelemnt2(reps.size(),reps));
            default:
                return nullptr;
         }
        }
};



#endif