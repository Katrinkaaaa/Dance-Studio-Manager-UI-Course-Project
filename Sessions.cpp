#include "DanceStudioApp.h"
#include <iostream>
#include <iomanip>
#include <cstddef>
#include <vector>

using namespace std;

void DanceStudioApp::showAllSessions() {
    if (sessions.empty()) {
        cout << "No sessions found.\n";
        return;
    }

    cout << left
        << setw(5) << "ID"
        << setw(28) << "Group"
        << setw(12) << "Day"
        << setw(8) << "Time"
        << setw(10) << "Duration"
        << setw(12) << "Recurring"
        << setw(12) << "Status"
        << "Note\n";
    cout << string(105, '-') << "\n";

    for (size_t i = 0; i < sessions.size(); ++i) {
        int gi = findGroupIndexById(sessions[i].groupId);
        string groupName = (gi == -1) ? "Unknown" : groups[gi].name;

        cout << left
            << setw(5) << sessions[i].id
            << setw(28) << groupName
            << setw(12) << dayOfWeekToString(sessions[i].dayOfWeek)
            << setw(8) << sessions[i].time
            << setw(10) << sessions[i].durationMin
            << setw(12) << (sessions[i].recurring ? "Yes" : "No")
            << setw(12) << (sessions[i].cancelled ? "Cancelled" : "Active")
            << sessions[i].note << "\n";
    }
}

void DanceStudioApp::addSessionInteractive() {
    showGroups();
    cout << "Group ID: ";
    int groupId = readInt();

    if (findGroupIndexById(groupId) == -1) {
        cout << "Group not found.\n";
        return;
    }

    cout << "Day of week (1 Monday ... 7 Sunday): ";
    int dayOfWeek = readInt();

    if (dayOfWeek < 1 || dayOfWeek > 7) {
        cout << "Invalid day of week.\n";
        return;
    }

    cout << "Time (HHMM): ";
    int time = readInt();

    cout << "Duration in minutes: ";
    int duration = readInt();

    bool recurring = readYesNo("Is this a weekly recurring session?");
    string note = readLine("Note: ");

    int id = addSessionRecord(groupId, dayOfWeek, time, duration, note, recurring);
    cout << "Session added with ID " << id << ".\n";
}

void DanceStudioApp::cancelCoachSession(int coachUserId) {
    showCoachSessions(coachUserId);
    cout << "Enter session ID to cancel: ";
    int sessionId = readInt();
    if (!coachOwnsSession(coachUserId, sessionId)) {
        cout << "You can cancel only your own sessions.\n";
        return;
    }

    int si = findSessionIndexById(sessionId);
    if (si == -1) {
        cout << "Session not found.\n";
        return;
    }

    sessions[si].cancelled = true;
    string note = readLine("Enter cancellation note: ");
    copyText(sessions[si].note, MAX_TEXT, note);
    cout << "Session cancelled.\n";
}

void DanceStudioApp::rescheduleCoachSession(int coachUserId) {
    showCoachSessions(coachUserId);
    cout << "Enter session ID to reschedule: ";
    int sessionId = readInt();

    if (!coachOwnsSession(coachUserId, sessionId)) {
        cout << "You can reschedule only your own sessions.\n";
        return;
    }

    int si = findSessionIndexById(sessionId);
    if (si == -1) {
        cout << "Session not found.\n";
        return;
    }

    cout << "Enter new day of week (1 Monday ... 7 Sunday): ";
    sessions[si].dayOfWeek = readInt();

    cout << "Enter new time (HHMM): ";
    sessions[si].time = readInt();

    string note = readLine("Enter note for reschedule: ");
    copyText(sessions[si].note, MAX_TEXT, note);
    sessions[si].cancelled = false;

    cout << "Session rescheduled.\n";
}

void DanceStudioApp::showCoachSessions(int coachUserId) {
    vector<Session> ownSessions;

    for (size_t i = 0; i < sessions.size(); ++i) {
        if (coachOwnsSession(coachUserId, sessions[i].id)) {
            ownSessions.push_back(sessions[i]);
        }
    }

    if (ownSessions.empty()) {
        cout << "No sessions found.\n";
        return;
    }

    cout << left
        << setw(5) << "ID"
        << setw(28) << "Group"
        << setw(12) << "Day"
        << setw(8) << "Time"
        << setw(10) << "Duration"
        << setw(12) << "Recurring"
        << setw(12) << "Status"
        << "Note\n";

    cout << string(105, '-') << "\n";

    for (size_t i = 0; i < ownSessions.size(); ++i) {
        int gi = findGroupIndexById(ownSessions[i].groupId);

        cout << left
            << setw(5) << ownSessions[i].id
            << setw(28) << (gi == -1 ? "Unknown" : groups[gi].name)
            << setw(12) << dayOfWeekToString(ownSessions[i].dayOfWeek)
            << setw(8) << ownSessions[i].time
            << setw(10) << ownSessions[i].durationMin
            << setw(12) << (ownSessions[i].recurring ? "Yes" : "No")
            << setw(12) << (ownSessions[i].cancelled ? "Cancelled" : "Active")
            << ownSessions[i].note << "\n";
    }
}

bool DanceStudioApp::addSessionFromUi(
    int groupId,
    int dayOfWeek,
    int time,
    int duration,
    const std::string& note
)
{
    if (findGroupIndexById(groupId) == -1)
        return false;

    if (dayOfWeek < 1 || dayOfWeek > 7)
        return false;

    if (time < 0 || time > 2359)
        return false;

    if (duration <= 0)
        return false;

    addSessionRecord(
        groupId,
        dayOfWeek,
        time,
        duration,
        note,
        true
    );

    saveSessions();

    return true;
}

bool DanceStudioApp::cancelSessionFromUi(int sessionId)
{
    int si = findSessionIndexById(sessionId);

    if (si == -1) {
        return false;
    }

    sessions[si].cancelled = true;
    saveSessions();

    return true;
}

std::string DanceStudioApp::getAllSessionsText() const
{
    std::string result = "========== ALL SESSIONS ==========\n\n";

    for (int day = 1; day <= 7; ++day) {
        result += dayOfWeekToString(day);
        result += "\n";

        bool found = false;

        for (const Session& s : sessions) {
            if (s.date != 0)
                continue;

            if (s.dayOfWeek != day)
                continue;

            int gi = findGroupIndexById(s.groupId);
            if (gi == -1)
                continue;

            found = true;

            result += "ID ";
            result += std::to_string(s.id);
            result += " | ";

            result += std::to_string(s.time / 100);
            result += ":";
            if (s.time % 100 < 10) result += "0";
            result += std::to_string(s.time % 100);

            result += " | ";
            result += groups[gi].name;

            result += " | ";
            result += std::to_string(s.durationMin);
            result += " min";

            if (s.cancelled)
                result += " | CANCELLED";

            if (strlen(s.note) > 0) {
                result += "\n   Note: ";
                result += s.note;
            }

            result += "\n\n";
        }

        if (!found) {
            result += "No sessions.\n";
        }

        result += "\n-----------------------------------\n\n";
    }

    return result;
}

bool DanceStudioApp::rescheduleSessionFromUi(int sessionId, int newDate, int newTime)
{
    int si = findSessionIndexById(sessionId);

    if (si == -1) {
        return false;
    }

    if (newTime < 0 || newTime > 2359) {
        return false;
    }

    int newDay = dayOfWeekFromDate(newDate);

    int movedStart = (newTime / 100) * 60 + (newTime % 100);
    int movedEnd = movedStart + sessions[si].durationMin;

    for (size_t i = 0; i < sessions.size(); ++i) {
        if (static_cast<int>(i) == si)
            continue;

        const Session& other = sessions[i];

        if (other.cancelled)
            continue;

        bool sameDay = false;

        if (other.date != 0) {
            sameDay = (other.date == newDate);
        }
        else {
            sameDay = (other.dayOfWeek == newDay);
        }

        if (!sameDay)
            continue;

        int otherStart = (other.time / 100) * 60 + (other.time % 100);
        int otherEnd = otherStart + other.durationMin;

        bool overlaps = movedStart < otherEnd && movedEnd > otherStart;

        if (overlaps) {
            return false;
        }
    }

    sessions[si].date = newDate;
    sessions[si].dayOfWeek = newDay;
    sessions[si].time = newTime;
    sessions[si].cancelled = false;

    saveSessions();
    return true;
}

std::string DanceStudioApp::getCoachSessionsText(int coachUserIndex) const
{
    if (coachUserIndex < 0 || coachUserIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int coachId = users[coachUserIndex].id;
    std::string result = "========== MY SESSIONS ==========\n\n";

    for (int day = 1; day <= 7; ++day) {
        result += dayOfWeekToString(day);
        result += "\n";

        bool found = false;

        for (const Session& s : sessions) {
            if (s.date != 0)
                continue;

            if (s.dayOfWeek != day)
                continue;

            if (!coachOwnsSession(coachId, s.id))
                continue;

            int gi = findGroupIndexById(s.groupId);
            if (gi == -1)
                continue;

            found = true;

            result += "ID ";
            result += std::to_string(s.id);
            result += " | ";

            result += std::to_string(s.time / 100);
            result += ":";
            if (s.time % 100 < 10) result += "0";
            result += std::to_string(s.time % 100);

            result += " | ";
            result += groups[gi].name;

            result += " | ";
            result += std::to_string(s.durationMin);
            result += " min";

            if (s.cancelled)
                result += " | CANCELLED";

            if (strlen(s.note) > 0) {
                result += "\n   Note: ";
                result += s.note;
            }

            result += "\n";
        }

        if (!found) {
            result += "No sessions.\n";
        }

        result += "\n-----------------------------------\n";
    }

    return result;
}

bool DanceStudioApp::editSessionNoteFromUi(int sessionId, const std::string& note)
{
    int si = findSessionIndexById(sessionId);

    if (si == -1) {
        return false;
    }

    copyText(sessions[si].note, MAX_TEXT, note);
    saveSessions();
    return true;
}
