#include "DanceStudioApp.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstddef>

using namespace std; 

void DanceStudioApp::showCalendarForUser(int userId, bool onlyMine, const string& styleFilter) {
    cout << "\n=== CALENDAR ===\n";

    vector<Session> sessionItems;
    vector<Event> eventItems;

    for (size_t i = 0; i < sessions.size(); ++i) {
        int gi = findGroupIndexById(sessions[i].groupId);
        if (gi == -1) continue;

        bool include = true;

        if (onlyMine && !userInGroup(userId, sessions[i].groupId)) include = false;

        if (!styleFilter.empty()) {
            string groupName = toLowerText(groups[gi].name);
            string filter = toLowerText(styleFilter);
            if (groupName.find(filter) == string::npos) include = false;
        }

        if (include) sessionItems.push_back(sessions[i]);
    }

    for (size_t i = 0; i < events.size(); ++i) {
        bool include = true;
        if (onlyMine && !eventAssignedToUser(events[i], userId)) include = false;
        if (include) eventItems.push_back(events[i]);
    }

    sort(sessionItems.begin(), sessionItems.end(), compareSessionDateTime);
    sort(eventItems.begin(), eventItems.end(), compareEventDateTime);

    cout << "\n--- SESSIONS ---\n";
    if (sessionItems.empty()) {
        cout << "No sessions to show.\n";
    }
    else {
        for (size_t i = 0; i < sessionItems.size(); ++i) {
            int gi = findGroupIndexById(sessionItems[i].groupId);
            cout << "Session ID: " << sessionItems[i].id
                << " | Group: " << (gi == -1 ? "Unknown" : groups[gi].name)
                << " | Date: " << sessionItems[i].date
                << " | Time: " << sessionItems[i].time
                << " | Status: " << (sessionItems[i].cancelled ? "Cancelled" : "Active")
                << "\n";
        }
    }

    cout << "\n--- EVENTS ---\n";
    if (eventItems.empty()) {
        cout << "No events to show.\n";
    }
    else {
        for (size_t i = 0; i < eventItems.size(); ++i) {
            cout << "Event ID: " << eventItems[i].id
                << " | " << eventTypeToString(eventItems[i].type)
                << " | Title: " << eventItems[i].title
                << " | Date: " << eventItems[i].date
                << " | Time: " << eventItems[i].time
                << "\n";
        }
    }
}

 void DanceStudioApp::calendarFilterMenu(int userId) {
    cout << "\n=== CALENDAR FILTER ===\n";
    cout << "1. Show only my events\n";
    cout << "2. Show all events\n";
    cout << "3. Show only one style\n";
    cout << "Choose: ";
    int choice = readInt();

    if (choice == 1) {
        showCalendarForUser(userId, true, "");
    }
    else if (choice == 2) {
        showCalendarForUser(userId, false, "");
    }
    else if (choice == 3) {
        string style = readLine("Enter style keyword (e.g. jazz, heels, contemporary): ");
        showCalendarForUser(userId, false, style);
    }
    else {
        cout << "Invalid choice.\n";
    }
}

 std::string DanceStudioApp::getMonthlyCalendarText(int userIndex) const
 {
     if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
         return "User not found.";
     }

     int userId = users[userIndex].id;

     int startDate = getCurrentDate();
     int endDate = addDaysSimple(startDate, 30);

     if (studioInfo.seasonStartDate != 0 && startDate < studioInfo.seasonStartDate)
         startDate = studioInfo.seasonStartDate;

     if (studioInfo.seasonEndDate != 0 && endDate > studioInfo.seasonEndDate)
         endDate = studioInfo.seasonEndDate;

     if (startDate > endDate)
         return "Season is over. No sessions to show.";

     std::string result = "========== MY CALENDAR: NEXT 30 DAYS ==========\n\n";

     bool foundAny = false;

     for (int date = startDate; date <= endDate; date = addDaysSimple(date, 1))
     {
         int day = dayOfWeekFromDate(date);
         std::string dayBlock;

         dayBlock += std::to_string(date);
         dayBlock += " | ";
         dayBlock += dayOfWeekToString(day);
         dayBlock += "\n";

         bool foundDay = false;

         for (const Session& s : sessions)
         {
             bool sessionMatchesDate = false;

             if (s.date != 0) {
                 sessionMatchesDate = (s.date == date);
             }
             else {
                 sessionMatchesDate = (s.dayOfWeek == day);
             }

             if (!sessionMatchesDate)
                 continue;

             int gi = findGroupIndexById(s.groupId);
             if (gi == -1)
                 continue;

             int role = users[userIndex].role;

             bool canSeeSession = false;

             if (role == ROLE_DANCER) {
                 canSeeSession = userInGroup(userId, s.groupId);
             }
             else if (role == ROLE_COACH || role == ROLE_ADMIN) {
                 canSeeSession = coachOwnsGroup(userId, s.groupId);
             }

             if (!canSeeSession)
                 continue;

             foundDay = true;
             foundAny = true;

             dayBlock += "SESSION | ID ";
             dayBlock += std::to_string(s.id);
             dayBlock += " | ";

             dayBlock += std::to_string(s.time / 100);
             dayBlock += ":";
             if (s.time % 100 < 10) dayBlock += "0";
             dayBlock += std::to_string(s.time % 100);

             dayBlock += " | ";
             dayBlock += groups[gi].name;

             if (strlen(s.note) > 0) {
                 dayBlock += " | Note: ";
                 dayBlock += s.note;
             }

             if (s.cancelled)
                 dayBlock += " | CANCELLED";

             dayBlock += "\n";
         }

         for (const Event& e : events)
         {
             if (e.date != date)
                 continue;

             bool canSeeEvent = false;

             int role = users[userIndex].role;

             if (role == ROLE_ADMIN) {
                 canSeeEvent = true;
             }
             else
             {
                 for (int i = 0; i < e.participantCount; ++i)
                 {
                     if (e.participantIds[i] == userId)
                     {
                         canSeeEvent = true;
                         break;
                     }
                 }

                 if (!canSeeEvent)
                 {
                     for (int i = 0; i < e.groupParticipantCount; ++i)
                     {
                         if (coachOwnsGroup(userId, e.groupParticipantIds[i]) ||
                             userInGroup(userId, e.groupParticipantIds[i]))
                         {
                             canSeeEvent = true;
                             break;
                         }
                     }
                 }
             }

             if (!canSeeEvent)
                 continue;

             foundDay = true;
             foundAny = true;

             dayBlock += "EVENT | ID ";
             dayBlock += std::to_string(e.id);
             dayBlock += " | ";

             dayBlock += std::to_string(e.time / 100);
             dayBlock += ":";

             if (e.time % 100 < 10)
                 dayBlock += "0";

             dayBlock += std::to_string(e.time % 100);

             dayBlock += " | ";
             dayBlock += e.title;

             if (strlen(e.note) > 0)
             {
                 dayBlock += " | Note: ";
                 dayBlock += e.note;
             }

             dayBlock += "\n";
         }

         if (foundDay) {
             result += dayBlock;
             result += "-----------------------------------\n\n";
         }
     }

     if (!foundAny) {
         return "No sessions or events in the next 30 days.";
     }

     return result;
 }
