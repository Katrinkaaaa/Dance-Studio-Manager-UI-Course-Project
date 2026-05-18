#include "DanceStudioApp.h"
#include <iostream>
#include <cstddef>
#include <sstream>

using namespace std;

void DanceStudioApp::showEvents() const {
    if (events.empty()) {
        cout << "No events found.\n";
        return;
    }

    for (size_t i = 0; i < events.size(); ++i) {
        cout << "Event ID: " << events[i].id
            << " | " << eventTypeToString(events[i].type)
            << " | Title: " << events[i].title
            << " | Date: " << events[i].date
            << " | Time: " << events[i].time
            << "\n";
    }
}

void DanceStudioApp::addEventInteractive() {
    cout << "Type (1-Competition, 2-Concert, 3-General): ";
    int type = readInt();
    if (type < EVENT_COMPETITION || type > EVENT_GENERAL) {
        cout << "Invalid event type.\n";
        return;
    }

    string title = readLine("Title: ");
    cout << "Date (YYYYMMDD): ";
    int date = readInt();
    cout << "Time (HHMM): ";
    int time = readInt();
    string note = readLine("Note: ");

    int id = addEventRecord(type, title, date, time, note);
    cout << "Event added with ID " << id << ".\n";
}

void DanceStudioApp::assignUserToEventInteractive() {
    showAllUsers();
    cout << "User ID: ";
    int userId = readInt();
    if (findUserIndexById(userId) == -1) {
        cout << "User not found.\n";
        return;
    }

    showEvents();
    cout << "Event ID: ";
    int eventId = readInt();

    if (!assignUserToEvent(userId, eventId)) {
        cout << "Could not assign user to event.\n";
        return;
    }

    cout << "User assigned to event.\n";
}

void DanceStudioApp::addToEventMenu() {
    while (true) {
        cout << "\n=== ADD TO EVENT ===\n";
        cout << "1. Add one user\n";
        cout << "2. Add full group\n";
        cout << "3. Add all dancers in studio\n";
        cout << "0. Back\n";
        cout << "Choose: ";

        int choice = readInt();

        switch (choice) {
        case 1: assignUserToEventInteractive(); break;
        case 2: addGroupToEventInteractive(); break;
        case 3: addAllDancersToEventInteractive(); break;
        case 0: return;
        default: cout << "Invalid choice.\n";
        }
    }
}

void DanceStudioApp::removeUserFromEventInteractive() {
    showEvents();
    cout << "Event ID: ";
    int eventId = readInt();

    int eventIndex = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].id == eventId) {
            eventIndex = static_cast<int>(i);
            break;
        }
    }

    if (eventIndex == -1) {
        cout << "Event not found.\n";
        return;
    }

    cout << "\nParticipants:\n";
    for (int i = 0; i < events[eventIndex].participantCount; ++i) {
        int ui = findUserIndexById(events[eventIndex].participantIds[i]);
        if (ui != -1) {
            cout << users[ui].id << ". " << users[ui].name << "\n";
        }
    }

    cout << "User ID to remove: ";
    int userId = readInt();

    int pos = -1;
    for (int i = 0; i < events[eventIndex].participantCount; ++i) {
        if (events[eventIndex].participantIds[i] == userId) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        cout << "User is not in this event.\n";
        return;
    }

    for (int i = pos; i < events[eventIndex].participantCount - 1; ++i) {
        events[eventIndex].participantIds[i] = events[eventIndex].participantIds[i + 1];
    }

    events[eventIndex].participantIds[events[eventIndex].participantCount - 1] = 0;
    events[eventIndex].participantCount--;

    cout << "User removed from event.\n";
}

void DanceStudioApp::addGroupToEventInteractive() {
    showEvents();
    cout << "Event ID: ";
    int eventId = readInt();

    int eventIndex = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].id == eventId) {
            eventIndex = static_cast<int>(i);
            break;
        }
    }

    if (eventIndex == -1) {
        cout << "Event not found.\n";
        return;
    }

    while (true) {
        cout << "\nAvailable groups (0 to finish):\n";
        showGroups();
        cout << "Group ID: ";
        int groupId = readInt();

        if (groupId == 0) {
            cout << "Finished adding groups to event.\n";
            return;
        }

        int gi = findGroupIndexById(groupId);
        if (gi == -1) {
            cout << "Group not found.\n";
            continue;
        }

        int added = 0;
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].role != ROLE_DANCER) continue;
            if (!userInGroup(users[i].id, groupId)) continue;

            if (!eventAssignedToUser(events[eventIndex], users[i].id)) {
                if (events[eventIndex].participantCount < MAX_PARTICIPANTS) {
                    events[eventIndex].participantIds[events[eventIndex].participantCount++] = users[i].id;
                    added++;
                }
            }
        }

        cout << "Added " << added << " dancers from group \"" << groups[gi].name << "\".\n";
    }
}

void DanceStudioApp::addAllDancersToEventInteractive() {
    showEvents();
    cout << "Event ID: ";
    int eventId = readInt();

    int eventIndex = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].id == eventId) {
            eventIndex = static_cast<int>(i);
            break;
        }
    }

    if (eventIndex == -1) {
        cout << "Event not found.\n";
        return;
    }

    int added = 0;
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].role != ROLE_DANCER) continue;

        if (!eventAssignedToUser(events[eventIndex], users[i].id)) {
            if (events[eventIndex].participantCount < MAX_PARTICIPANTS) {
                events[eventIndex].participantIds[events[eventIndex].participantCount++] = users[i].id;
                added++;
            }
        }
    }

    cout << "Added " << added << " dancers from the whole studio to the event.\n";
}

void DanceStudioApp::showEventParticipantsInteractive() {
    showEvents();
    cout << "Event ID: ";
    int eventId = readInt();

    int eventIndex = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].id == eventId) {
            eventIndex = static_cast<int>(i);
            break;
        }
    }

    if (eventIndex == -1) {
        cout << "Event not found.\n";
        return;
    }

    cout << "\n=== EVENT PARTICIPANTS ===\n";
    cout << "Event: " << events[eventIndex].title << "\n";

    if (events[eventIndex].participantCount == 0) {
        cout << "No participants in this event.\n";
        return;
    }

    for (int i = 0; i < events[eventIndex].participantCount; ++i) {
        int ui = findUserIndexById(events[eventIndex].participantIds[i]);
        if (ui != -1) {
            cout << users[ui].id << ". " << users[ui].name
                << " | Phone: " << users[ui].phone << "\n";
        }
    }
}

std::string DanceStudioApp::getEventsTextForUser(int userIndex, bool onlyMine) const {
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int userId = users[userIndex].id;
    std::string result;

    for (size_t i = 0; i < events.size(); ++i) {
        if (onlyMine && !eventAssignedToUser(events[i], userId)) {
            continue;
        }

        result += "Event ID: " + std::to_string(events[i].id) + "\n";
        result += "Type: ";
        result += eventTypeToString(events[i].type);
        result += "\nTitle: ";
        result += events[i].title;
        result += "\nDate: " + std::to_string(events[i].date);
        result += "\nTime: " + std::to_string(events[i].time);
        result += "\nNote: ";
        result += events[i].note;
        result += "\n-----------------------------\n";
    }

    if (result.empty()) {
        result = "No events found.";
    }

    return result;
}

bool DanceStudioApp::deleteEventById(int eventId) {
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].id == eventId) {
            events.erase(events.begin() + i);
            saveEvents();
            return true;
        }
    }

    return false;
}

bool DanceStudioApp::addEventFromUi(const std::string& title, int date, int time, int type, const std::string& note) {
    if (title.empty()) return false;
    if (date <= 0) return false;
    if (time < 0 || time > 2359) return false;
    if (type < EVENT_COMPETITION || type > EVENT_GENERAL) return false;

    addEventRecord(type, title, date, time, note);
    saveEvents();
    return true;
}

std::string DanceStudioApp::searchEventsByTitleText(const std::string& keyword) const {
    std::string result;

    for (const Event& eventItem : events) {
        std::string title = eventItem.title;
        std::string key = keyword;

        title = toLowerText(title);
        key = toLowerText(key);

        if (title.find(key) != std::string::npos) {
            result += "ID: " + std::to_string(eventItem.id);
            result += " | ";
            result += eventTypeToString(eventItem.type);
            result += " | Title: ";
            result += eventItem.title;
            result += " | Date: " + std::to_string(eventItem.date);
            result += " | Time: " + std::to_string(eventItem.time);
            result += "\n";
        }
    }

    if (result.empty()) {
        result = "No events found.";
    }

    return result;
}

bool DanceStudioApp::addUserToEventFromUi(int eventId, int userId)
{
    int ei = findEventIndexById(eventId);
    if (ei == -1) return false;

    if (findUserIndexById(userId) == -1) return false;

    for (int i = 0; i < events[ei].participantCount; ++i) {
        if (events[ei].participantIds[i] == userId) return false;
    }

    if (events[ei].participantCount >= MAX_PARTICIPANTS) return false;

    events[ei].participantIds[events[ei].participantCount++] = userId;
    saveEvents();
    return true;
}

bool DanceStudioApp::addGroupToEventFromUi(int eventId, int groupId)
{
    int ei = findEventIndexById(eventId);

    if (ei == -1)
        return false;

    if (findGroupIndexById(groupId) == -1)
        return false;

    Event& e = events[ei];

    for (int i = 0; i < e.groupParticipantCount; ++i) {
        if (e.groupParticipantIds[i] == groupId) {
            return true;
        }
    }

    if (e.groupParticipantCount >= MAX_GROUPS)
        return false;

    e.groupParticipantIds[e.groupParticipantCount] = groupId;
    e.groupParticipantCount++;

    saveEvents();

    return true;
}

bool DanceStudioApp::addAllDancersToEventFromUi(int eventId)
{
    int ei = findEventIndexById(eventId);
    if (ei == -1) return false;

    bool addedAny = false;

    for (const User& u : users) {
        if (u.role != ROLE_DANCER) continue;
        if (events[ei].participantCount >= MAX_PARTICIPANTS) break;

        bool already = false;
        for (int i = 0; i < events[ei].participantCount; ++i) {
            if (events[ei].participantIds[i] == u.id) {
                already = true;
                break;
            }
        }

        if (!already) {
            events[ei].participantIds[events[ei].participantCount++] = u.id;
            addedAny = true;
        }
    }

    if (addedAny) saveEvents();
    return addedAny;
}

bool DanceStudioApp::removeUserFromEventFromUi(int eventId, int userId)
{
    int ei = findEventIndexById(eventId);
    if (ei == -1) return false;

    for (int i = 0; i < events[ei].participantCount; ++i) {
        if (events[ei].participantIds[i] == userId) {
            for (int j = i; j < events[ei].participantCount - 1; ++j) {
                events[ei].participantIds[j] = events[ei].participantIds[j + 1];
            }

            events[ei].participantCount--;
            saveEvents();
            return true;
        }
    }

    return false;
}

std::string DanceStudioApp::getEventParticipantsText(int eventId) const
{
    int ei = findEventIndexById(eventId);
    if (ei == -1) return "Event not found.";

    const Event& e = events[ei];

    std::string result = "EVENT PARTICIPANTS\n\n";
    result += "Event: ";
    result += e.title;
    result += "\n\n";

    result += "USER PARTICIPANTS\n\n";

    if (e.participantCount == 0) {
        result += "No individual participants.\n";
    }
    else {
        for (int i = 0; i < e.participantCount; ++i) {
            int ui = findUserIndexById(e.participantIds[i]);

            result += "ID: " + std::to_string(e.participantIds[i]);
            result += " | ";
            result += (ui == -1 ? "Unknown user" : users[ui].name);
            result += "\n";
        }
    }

    result += "\nGROUP PARTICIPANTS\n\n";

    if (e.groupParticipantCount == 0) {
        result += "No group participants.\n";
    }
    else {

        for (int i = 0; i < e.groupParticipantCount; ++i)
        {
            int gi = findGroupIndexById(e.groupParticipantIds[i]);

            if (gi == -1)
                continue;

            result += "GROUP: ";
            result += groups[gi].name;
            result += "\n";

            bool foundMembers = false;

            for (size_t u = 0; u < users.size(); ++u)
            {
                for (int g = 0; g < users[u].groupCount; ++g)
                {
                    if (users[u].groupIds[g] == groups[gi].id)
                    {
                        result += "   - ";
                        result += users[u].name;
                        result += "\n";

                        foundMembers = true;
                        break;
                    }
                }
            }

            if (!foundMembers) {
                result += "   No dancers in this group.\n";
            }

            result += "\n";
        }
    }

    return result;
}

std::string DanceStudioApp::getEventHistoryText(int userIndex) const
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int userId = users[userIndex].id;

    std::string result = "EVENT HISTORY\n\n";
    bool found = false;

    for (const Event& e : events) {
        bool participant = false;

        for (int i = 0; i < e.participantCount; ++i) {
            if (e.participantIds[i] == userId) {
                participant = true;
                break;
            }
        }

        if (!participant) {
            continue;
        }

        found = true;

        result += "Event ID: " + std::to_string(e.id) + "\n";
        result += "Type: ";
        result += eventTypeToString(e.type);
        result += "\nTitle: ";
        result += e.title;
        result += "\nDate: " + std::to_string(e.date);
        result += "\nTime: " + std::to_string(e.time);
        result += "\nNote: ";
        result += e.note;
        result += "\n-----------------------------\n\n";
    }

    return found ? result : "No event history found.";
}
