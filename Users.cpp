#include "DanceStudioApp.h"
#include <iostream>
#include <iomanip>
#include "DanceStudioApp.h"
#include <string>

using namespace std; 

void DanceStudioApp::showAllUsers() const {
    if (users.empty()) {
        cout << "No users found.\n";
        return;
    }

    cout << left
        << setw(5) << "ID"
        << setw(22) << "Name"
        << setw(20) << "Phone"
        << setw(12) << "Role"
        << setw(12) << "Status"
        << "Instagram\n";

    cout << string(85, '-') << "\n";

    for (size_t i = 0; i < users.size(); ++i) {
        string statusStr;

        if (users[i].status == 0) statusStr = "Pending";
        else if (users[i].status == 1) statusStr = "Approved";
        else if (users[i].status == 2) statusStr = "Rejected";

        cout << left
            << setw(5) << users[i].id
            << setw(22) << users[i].name
            << setw(20) << users[i].phone
            << setw(12) << roleToString(users[i].role)
            << setw(12) << statusStr
            << users[i].instagram
            << "\n";
    }
}

void DanceStudioApp::addUserInteractive(int role) {
    string name = readLine("Name: ");
    string phone = readLine("Phone: ");
    string password = readLine("Password: ");
    string instagram = readLine("Instagram link (or leave empty): ");

    if (!isValidPhone(phone)) {
        cout << "Phone must contain exactly 8 digits.\n";
        return;
    }

    if (!isValidPassword(password)) {
        cout << "Password must contain at least 8 letters or digits.\n";
        return;
    }

    if (findUserIdByPhone(phone) != -1) {
        cout << "A user with this phone already exists.\n";
        return;
    }

    int id = addUserRecord(name, phone, password, role, instagram);
    cout << "User added with ID " << id << ".\n";
}

void DanceStudioApp::deleteUserInteractive() {
    showAllUsers();

    cout << "Enter user ID to delete (0 - cancel): ";
    int id = readInt();

    if (id == 0) return;

    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].id == id) {

            if (users[i].role == ROLE_ADMIN) {
                cout << "Cannot delete admin.\n";
                return;
            }

            users.erase(users.begin() + i);

            cout << "User deleted.\n";
            return;
        }
    }

    cout << "User not found.\n";
}

void DanceStudioApp::showUsersByRole(int role) const {
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].role == role) {
            cout << "ID: " << users[i].id
                << " | Name: " << users[i].name
                << " | Phone: " << users[i].phone << "\n";
        }
    }
}

void DanceStudioApp::showCoachesAndAdmins() const {
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].role == ROLE_COACH || users[i].role == ROLE_ADMIN) {
            cout << "ID: " << users[i].id
                << " | Name: " << users[i].name
                << " | Role: " << roleToString(users[i].role) << "\n";
        }
    }
}

std::string DanceStudioApp::getPendingUsersText() const
{
    std::string result;

    for (const User& user : users) {
        if (user.status == 0) {
            result += "ID: " + std::to_string(user.id);
            result += " | Name: ";
            result += user.name;
            result += " | Phone: ";
            result += user.phone;
            result += "\n";
        }
    }

    return result.empty() ? "No pending users." : result;
}

bool DanceStudioApp::approveUserFromUi(int userId)
{
    int ui = findUserIndexById(userId);
    if (ui == -1) return false;

    users[ui].status = 1;
    saveUsers();
    return true;
}

bool DanceStudioApp::rejectUserFromUi(int userId)
{
    int ui = findUserIndexById(userId);
    if (ui == -1) return false;

    users[ui].status = 2;
    saveUsers();
    return true;
}

bool DanceStudioApp::addCoachFromUi(const std::string& name, const std::string& phone, const std::string& password)
{
    if (name.empty()) return false;
    if (!isValidPhone(phone)) return false;
    if (!isValidPassword(password)) return false;
    if (findUserIdByPhone(phone) != -1) return false;

    int id = addUserRecord(name, phone, password, ROLE_COACH, "");

    int ui = findUserIndexById(id);
    if (ui != -1) {
        users[ui].status = 1;
    }

    saveUsers();
    return true;
}

bool DanceStudioApp::deleteUserFromUi(int userId)
{
    int ui = findUserIndexById(userId);

    if (ui == -1) {
        return false;
    }

    if (users[ui].role == ROLE_ADMIN) {
        return false;
    }

    users.erase(users.begin() + ui);
    saveUsers();

    return true;
}

std::string DanceStudioApp::getUserInstagramText(int userIndex) const
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    std::string result = "MY INSTAGRAM\n\n";

    if (strlen(users[userIndex].instagram) == 0) {
        result += "No Instagram link added.";
    }
    else {
        result += users[userIndex].instagram;
    }

    return result;
}

bool DanceStudioApp::updateUserInstagramFromUi(int userIndex, const std::string& link)
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size()))
        return false;

    if (link.empty())
        return false;

    copyText(users[userIndex].instagram, MAX_LINK, link);
    saveUsers();

    return true;
}

std::string DanceStudioApp::getCoachesInfoText() const
{
    std::string result = "========== COACHES ==========\n\n";

    bool found = false;

    for (const User& coach : users) {
        if (coach.role != ROLE_COACH && coach.role != ROLE_ADMIN)
            continue;

        found = true;

        result += "Coach: ";
        result += coach.name;
        result += "\n";

        result += "Instagram: ";
        result += strlen(coach.instagram) > 0 ? coach.instagram : "No link";
        result += "\n";

        result += "Groups / Styles:\n";

        bool hasGroups = false;

        for (const Group& g : groups) {
            if (g.coachUserId == coach.id) {
                hasGroups = true;
                result += "- ";
                result += g.name;
                result += "\n";
            }
        }

        if (!hasGroups) {
            result += "- No groups assigned\n";
        }

        result += "\n-----------------------------\n\n";
    }

    return found ? result : "No coaches found.";
}
