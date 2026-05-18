#include "DanceStudioApp.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

void DanceStudioApp::showGroups() const {
    if (groups.empty()) {
        cout << "No groups found.\n";
        return;
    }

    cout << left
        << setw(5) << "ID"
        << setw(28) << "Name"
        << setw(8) << "Coach"
        << setw(10) << "Capacity"
        << "\n";
    cout << string(55, '-') << "\n";

    for (size_t i = 0; i < groups.size(); ++i) {
        cout << left
            << setw(5) << groups[i].id
            << setw(28) << groups[i].name
            << setw(8) << groups[i].coachUserId
            << setw(10) << groups[i].capacity
            << "\n";
    }
}

void DanceStudioApp::addGroupInteractive() {
    string name = readLine("Group name: ");
    showCoachesAndAdmins();
    cout << "Coach user ID: ";
    int coachUserId = readInt();

    int ui = findUserIndexById(coachUserId);
    if (ui == -1 || (users[ui].role != ROLE_COACH && users[ui].role != ROLE_ADMIN)) {
        cout << "Invalid coach/admin ID.\n";
        return;
    }

    cout << "Capacity: ";
    int capacity = readInt();
    string description = readLine("Description: ");
    string rules = readLine("Rules: ");

    int id = addGroupRecord(name, coachUserId, capacity, description, rules);
    cout << "Group added with ID " << id << ".\n";
}

void DanceStudioApp::assignDancerToGroupInteractive() {
    showUsersByRole(ROLE_DANCER);
    cout << "Dancer user ID: ";
    int userId = readInt();

    int ui = findUserIndexById(userId);
    if (ui == -1 || users[ui].role != ROLE_DANCER) {
        cout << "Invalid dancer ID.\n";
        return;
    }

    showGroups();
    cout << "Group ID: ";
    int groupId = readInt();

    if (findGroupIndexById(groupId) == -1) {
        cout << "Group not found.\n";
        return;
    }

    if (!assignUserToGroup(userId, groupId)) {
        cout << "Could not assign dancer to group.\n";
        return;
    }

    cout << "Dancer assigned to group.\n";
}

void DanceStudioApp::removeUserFromGroupInteractive() {
    showUsersByRole(ROLE_DANCER);
    cout << "Enter dancer user ID: ";
    int userId = readInt();

    int ui = findUserIndexById(userId);
    if (ui == -1 || users[ui].role != ROLE_DANCER) {
        cout << "Dancer not found.\n";
        return;
    }

    if (users[ui].groupCount == 0) {
        cout << "This dancer has no groups.\n";
        return;
    }

    cout << "\nDancer groups:\n";
    for (int i = 0; i < users[ui].groupCount; ++i) {
        int gi = findGroupIndexById(users[ui].groupIds[i]);
        if (gi != -1) {
            cout << groups[gi].id << ". " << groups[gi].name << "\n";
        }
    }

    cout << "Enter group ID to remove: ";
    int groupId = readInt();

    int pos = -1;
    for (int i = 0; i < users[ui].groupCount; ++i) {
        if (users[ui].groupIds[i] == groupId) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        cout << "This dancer is not in that group.\n";
        return;
    }

    for (int i = pos; i < users[ui].groupCount - 1; ++i) {
        users[ui].groupIds[i] = users[ui].groupIds[i + 1];
    }

    users[ui].groupIds[users[ui].groupCount - 1] = 0;
    users[ui].groupCount--;

    cout << "Dancer removed from group.\n";
}

void DanceStudioApp::showUserGroups(int userId) const {
    int ui = findUserIndexById(userId);
    if (ui == -1) return;

    if (users[ui].groupCount == 0) {
        cout << "No groups assigned.\n";
        return;
    }

    cout << "\n=== MY GROUPS ===\n";
    for (int i = 0; i < users[ui].groupCount; ++i) {
        int gi = findGroupIndexById(users[ui].groupIds[i]);
        if (gi == -1) continue;

        int coachIndex = findUserIndexById(groups[gi].coachUserId);
        cout << "Group ID: " << groups[gi].id << "\n";
        cout << "Name: " << groups[gi].name << "\n";
        cout << "Coach: " << (coachIndex == -1 ? "Unknown" : users[coachIndex].name) << "\n";
        cout << "Capacity: " << groups[gi].capacity << "\n";
        cout << "Description: " << groups[gi].description << "\n";
        cout << "Rules: " << groups[gi].rules << "\n";
        cout << "-----------------------------\n";
    }
}

std::string DanceStudioApp::getGroupsTextForUser(int userIndex) const {
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    if (users[userIndex].groupCount == 0) {
        return "No groups assigned.";
    }

    std::string result;

    for (int i = 0; i < users[userIndex].groupCount; ++i) {
        int gi = findGroupIndexById(users[userIndex].groupIds[i]);
        if (gi != -1) {
            result += "- ";
            result += groups[gi].name;
            result += "\n";
        }
    }

    return result;
}

std::string DanceStudioApp::getGroupDancersText(int groupId) const
{
    if (findGroupIndexById(groupId) == -1) {
        return "Group not found.";
    }

    std::string result;

    for (const User& user : users) {
        if (user.role == ROLE_DANCER && userInGroup(user.id, groupId)) {
            result += "ID: " + std::to_string(user.id);
            result += " | Name: ";
            result += user.name;
            result += " | Phone: ";
            result += user.phone;
            result += "\n";
        }
    }

    return result.empty() ? "No dancers in this group." : result;
}

std::string DanceStudioApp::getAllGroupsText() const
{
    std::string result;

    for (const Group& g : groups)
    {
        int ui = findUserIndexById(g.coachUserId);

        result += "ID: " + std::to_string(g.id);

        result += "\nName: ";
        result += g.name;

        result += "\nCoach: ";

        if (ui == -1)
            result += "Unknown";
        else
            result += users[ui].name;

        result += "\nCoach ID in group: ";
        result += std::to_string(g.coachUserId);

        if (ui != -1) {
            result += "\nActual coach user ID: ";
            result += std::to_string(users[ui].id);
        }

        result += "\nCapacity: ";
        result += std::to_string(g.capacity);

        result += "\nDescription: ";
        result += g.description;

        result += "\nRules: ";
        result += g.rules;

        result += "\nStatus: ";
        result += g.closed ? "Closed" : "Open";

        result += "\n----------------------\n";
    }

    return result;
}

bool DanceStudioApp::renameGroupFromUi(int groupId, const std::string& newName)
{
    if (newName.empty()) return false;

    int gi = findGroupIndexById(groupId);
    if (gi == -1) return false;

    copyText(groups[gi].name, MAX_NAME, newName);
    saveGroups();

    return true;
}

std::string DanceStudioApp::getAvailableGroupsForJoinText() const
{
    std::string result = "AVAILABLE GROUPS\n\n";

    bool found = false;

    for (const Group& g : groups)
    {
        if (g.closed)
            continue;

        if (std::string(g.name) == "Advanced Technique")
            continue;

        int currentCount = 0;

        for (const User& u : users)
        {
            for (int i = 0; i < u.groupCount; ++i)
            {
                if (u.groupIds[i] == g.id)
                {
                    currentCount++;
                }
            }
        }

        result += "ID: ";
        result += std::to_string(g.id);

        result += "\nName: ";
        result += g.name;

        result += "\nCapacity: ";
        result += std::to_string(currentCount);
        result += "/";
        result += std::to_string(g.capacity);

        if (currentCount >= g.capacity)
        {
            result += " [FULL]";
        }

        result += "\nDescription: ";
        result += g.description;

        result += "\n\n----------------------\n\n";

        found = true;
    }

    if (!found) {
        return "No available groups.";
    }

    return result;
}

int DanceStudioApp::findGroupIdByName(const std::string& name) const
{
    for (const Group& g : groups) {
        if (name == g.name) {
            return g.id;
        }
    }

    return -1;
}

std::vector<std::string> DanceStudioApp::getAvailableGroupNamesForUi() const
{
    std::vector<std::string> result;

    for (const Group& g : groups) {
        if (g.closed)
            continue;

        int currentCount = 0;

        for (const User& u : users) {
            for (int i = 0; i < u.groupCount; ++i) {
                if (u.groupIds[i] == g.id) {
                    currentCount++;
                }
            }
        }

        if (currentCount >= g.capacity)
            continue;

        result.push_back(g.name);
    }

    return result;
}

bool DanceStudioApp::createGroupFromUi(
    const std::string& name,
    int coachUserId,
    int style,
    int capacity,
    int minAge
)
{
    if (name.empty()) return false;

    int ui = findUserIndexById(coachUserId);
    if (ui == -1) return false;

    if (users[ui].role != ROLE_COACH && users[ui].role != ROLE_ADMIN)
        return false;

    if (capacity <= 0)
        return false;

    addGroupRecord(
        name,
        coachUserId,
        capacity,
        "Added from UI",
        "Regular attendance is recommended."
    );

    saveAll();
    return true;
}

bool DanceStudioApp::addUserToGroupFromUi(int userId, int groupId)
{
    int ui = findUserIndexById(userId);

    if (ui == -1)
        return false;

    if (users[ui].role != ROLE_DANCER)
        return false;

    if (findGroupIndexById(groupId) == -1)
        return false;

    bool ok = assignUserToGroup(userId, groupId);

    if (ok)
        saveAll();

    return ok;
}

bool DanceStudioApp::setGroupClosedFromUi(int groupId, bool closed)
{
    int gi = findGroupIndexById(groupId);

    if (gi == -1)
        return false;

    groups[gi].closed = closed;
    saveAll();

    return true;
}

bool DanceStudioApp::updateGroupDescriptionFromUi(int groupId, const std::string& description)
{
    int gi = findGroupIndexById(groupId);

    if (gi == -1 || description.empty())
        return false;

    copyText(groups[gi].description, MAX_TEXT, description);
    saveGroups();

    return true;
}

bool DanceStudioApp::updateGroupRulesFromUi(int groupId, const std::string& rules)
{
    int gi = findGroupIndexById(groupId);

    if (gi == -1 || rules.empty())
        return false;

    copyText(groups[gi].rules, MAX_TEXT, rules);
    saveGroups();

    return true;
}

bool DanceStudioApp::removeDancerFromGroupFromUi(int userId, int groupId)
{
    int ui = findUserIndexById(userId);

    if (ui == -1)
        return false;

    if (users[ui].role != ROLE_DANCER)
        return false;

    for (int i = 0; i < users[ui].groupCount; ++i) {
        if (users[ui].groupIds[i] == groupId) {

            for (int j = i; j < users[ui].groupCount - 1; ++j) {
                users[ui].groupIds[j] = users[ui].groupIds[j + 1];
            }

            users[ui].groupCount--;
            users[ui].groupIds[users[ui].groupCount] = 0;

            saveUsers();
            return true;
        }
    }

    return false;
}
