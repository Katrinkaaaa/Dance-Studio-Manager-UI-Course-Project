#include "DanceStudioApp.h"
#include <algorithm>
#include <string>
#include <vector>

std::string DanceStudioApp::filterUsersByRoleText(int role) const {
    std::string result;

    for (const User& user : users) {
        if (user.role == role) {
            result += "ID: " + std::to_string(user.id);
            result += " | Name: ";
            result += user.name;
            result += " | Phone: ";
            result += user.phone;
            result += " | Role: ";
            result += roleToString(user.role);
            result += "\n";
        }
    }

    if (result.empty()) {
        result = "No users found for this role.";
    }

    return result;
}

std::string DanceStudioApp::filterGroupsByCoachText(int coachUserId) const {
    std::string result;

    for (const Group& group : groups) {
        if (group.coachUserId == coachUserId) {
            result += "ID: " + std::to_string(group.id);
            result += " | Name: ";
            result += group.name;
            result += " | Capacity: " + std::to_string(group.capacity);
            result += "\n";
        }
    }

    if (result.empty()) {
        result = "No groups found for this coach/admin.";
    }

    return result;
}

std::string DanceStudioApp::filterEventsByTypeText(int eventType) const {
    std::string result;

    for (const Event& eventItem : events) {
        if (eventItem.type == eventType) {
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
        result = "No events found for this type.";
    }

    return result;
}

std::string DanceStudioApp::sortUsersByNameText() const {
    std::vector<User> sortedUsers = users;

    std::sort(sortedUsers.begin(), sortedUsers.end(),
        [](const User& a, const User& b) {
            return std::string(a.name) < std::string(b.name);
        });

    std::string result;

    for (const User& user : sortedUsers) {
        result += "ID: " + std::to_string(user.id);
        result += " | Name: ";
        result += user.name;
        result += " | Role: ";
        result += roleToString(user.role);
        result += "\n";
    }

    if (result.empty()) {
        result = "No users found.";
    }

    return result;
}

std::string DanceStudioApp::sortEventsByDateText() const {
    std::vector<Event> sortedEvents = events;

    std::sort(sortedEvents.begin(), sortedEvents.end(),
        [](const Event& a, const Event& b) {
            if (a.date != b.date) return a.date < b.date;
            return a.time < b.time;
        });

    std::string result;

    for (const Event& eventItem : sortedEvents) {
        result += "ID: " + std::to_string(eventItem.id);
        result += " | ";
        result += eventTypeToString(eventItem.type);
        result += " | Title: ";
        result += eventItem.title;
        result += " | Date: " + std::to_string(eventItem.date);
        result += " | Time: " + std::to_string(eventItem.time);
        result += "\n";
    }

    if (result.empty()) {
        result = "No events found.";
    }

    return result;
}

std::string DanceStudioApp::getSummaryText() const {
    int dancerCount = 0;
    int coachCount = 0;
    int adminCount = 0;
    int activeMemberships = 0;
    int pendingMemberships = 0;

    for (const User& user : users) {
        if (user.role == ROLE_DANCER) dancerCount++;
        else if (user.role == ROLE_COACH) coachCount++;
        else if (user.role == ROLE_ADMIN) adminCount++;
    }

    for (const Membership& membership : memberships) {
        if (membership.active) activeMemberships++;
        else pendingMemberships++;
    }

    std::string result;
    result += "SUMMARY\n\n";
    result += "Total users: " + std::to_string(users.size()) + "\n";
    result += "Dancers: " + std::to_string(dancerCount) + "\n";
    result += "Coaches: " + std::to_string(coachCount) + "\n";
    result += "Admins: " + std::to_string(adminCount) + "\n";
    result += "Groups: " + std::to_string(groups.size()) + "\n";
    result += "Sessions: " + std::to_string(sessions.size()) + "\n";
    result += "Events: " + std::to_string(events.size()) + "\n";
    result += "Active memberships: " + std::to_string(activeMemberships) + "\n";
    result += "Pending memberships: " + std::to_string(pendingMemberships) + "\n";
    result += "Absences submitted: " + std::to_string(absences.size()) + "\n";

    return result;
}

std::string DanceStudioApp::searchUsersByNameText(const std::string& keyword) const {
    std::string result;
    std::string key = toLowerText(keyword);

    for (const User& user : users) {
        std::string name = toLowerText(user.name);

        if (name.find(key) != std::string::npos) {
            result += "ID: " + std::to_string(user.id);
            result += " | Name: ";
            result += user.name;
            result += " | Phone: ";
            result += user.phone;
            result += " | Role: ";
            result += roleToString(user.role);
            result += "\n";
        }
    }

    return result.empty() ? "No users found." : result;
}

std::string DanceStudioApp::searchGroupsByNameText(const std::string& keyword) const {
    std::string result;
    std::string key = toLowerText(keyword);

    for (const Group& group : groups) {
        std::string name = toLowerText(group.name);

        if (name.find(key) != std::string::npos) {
            result += "ID: " + std::to_string(group.id);
            result += " | Name: ";
            result += group.name;
            result += " | Coach ID: " + std::to_string(group.coachUserId);
            result += " | Capacity: " + std::to_string(group.capacity);
            result += "\n";
        }
    }

    return result.empty() ? "No groups found." : result;
}

std::string DanceStudioApp::filterActiveMembershipsText() const {
    std::string result;

    for (const Membership& membership : memberships) {
        if (membership.active) {
            result += "Membership ID: " + std::to_string(membership.id);
            result += " | User ID: " + std::to_string(membership.userId);
            result += " | Type: ";
            result += membershipTypeToString(membership.type);
            result += " | Valid until: " + std::to_string(membership.validUntil);
            result += "\n";
        }
    }

    return result.empty() ? "No active memberships found." : result;
}

std::string DanceStudioApp::sortEventsByTitleText() const {
    std::vector<Event> sortedEvents = events;

    std::sort(sortedEvents.begin(), sortedEvents.end(),
        [](const Event& a, const Event& b) {
            return std::string(a.title) < std::string(b.title);
        });

    std::string result;

    for (const Event& eventItem : sortedEvents) {
        result += "ID: " + std::to_string(eventItem.id);
        result += " | ";
        result += eventTypeToString(eventItem.type);
        result += " | Title: ";
        result += eventItem.title;
        result += " | Date: " + std::to_string(eventItem.date);
        result += " | Time: " + std::to_string(eventItem.time);
        result += "\n";
    }

    return result.empty() ? "No events found." : result;
}
