#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../doctest.h"

#include "../Agenda/agenda.cpp"
#include "../Data_structures/LightHybrid.h"
#include "../Data_structures/event.h"  // Make sure shared_ptr<event> and event struct are accessible

TEST_CASE("Add and search event in HybridAgenda") {
    Agenda ag;
    LightAgenda agenda;
    auto ev = make_shared<event>();
    ev->title = "Meeting";
    ev->date = "2025-04-10";
    ev->type = "Work";
    ev->fav = true;
    ev->priority = 5;
    ev->keyword = "team";

    agenda.add(ev);

    CHECK(agenda.search(ev) != nullptr);
    CHECK(agenda.search(ev)->title == "Meeting");
}

TEST_CASE("Remove event from HybridAgenda") {
    Agenda ag;
    LightAgenda agenda;
    auto ev = make_shared<event>();
    ev->title = "Conference";
    ev->date = "2025-04-11";
    ev->type = "Work";
    ev->fav = false;
    ev->priority = 3;

    agenda.add(ev);
    agenda.remove(ev);
    CHECK(agenda.search(ev) == nullptr);
}

TEST_CASE("Favorite events are added to recentEvents") {
    Agenda ag;
    LightAgenda agenda;
    auto ev = make_shared<event>();
    ev->title = "Lunch";
    ev->date = "2025-04-12";
    ev->type = "Personal";
    ev->fav = true;
    ev->priority = 7;

    agenda.add(ev);

    auto events = agenda.getAllEvents();
    CHECK(events.size() == 1);
    CHECK(events[0]->title == "Lunch");
}

TEST_CASE("Filter events by date range") {
    Agenda ag;
    LightAgenda agenda;

    auto ev1 = make_shared<event>();
    ev1->title = "Alpha";
    ev1->date = "2025-04-10";
    ev1->type = "Type1";

    auto ev2 = make_shared<event>();
    ev2->title = "Beta";
    ev2->date = "2025-04-15";
    ev2->type = "Type1";

    agenda.add(ev1);
    agenda.add(ev2);

    auto filtered = agenda.filterEventsByRange("2025-04-09", "2025-04-12");
    CHECK(filtered.size() == 1);
    CHECK(filtered[0]->title == "Alpha");
}
