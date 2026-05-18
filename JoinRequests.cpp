#include "DanceStudioApp.h"
#include <iostream>
#include <cstring>
#include <cstddef>
#include <vector>
#include <sstream>

using namespace std; 

void DanceStudioApp::submitJoinRequest(int userIndex) {
    cout << "\n=== JOIN REQUEST ===\n";

    showLevelDescriptions();

    cout << "Do you want to view full style information? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore();

    if (choice == 'y' || choice == 'Y') {
        showFullStylesInfo();
    }

    // show groups
    showAvailableGroupsForRequests();

    cout << "How many groups do you want to apply for? ";
    int count = readInt();

    if (count <= 0) {
        cout << "Invalid number.\n";
        return;
    }

    vector<int> selectedGroups;

    for (int i = 0; i < count; ++i) {
        cout << "Enter group number: ";
        int groupId = readInt();

        if (findGroupIndexById(groupId) == -1) {
            cout << "Invalid group ID.\n";
            --i;
            continue;
        }

        selectedGroups.push_back(groupId);
    }

    // creating a request
    JoinRequest req;
    req.id = nextJoinRequestId();

    // users info
    strcpy_s(req.firstName, sizeof(req.firstName), users[userIndex].name);
    strcpy_s(req.lastName, sizeof(req.lastName), "");
    req.age = 0;

    strcpy_s(req.experience, sizeof(req.experience), "JOIN_GROUP_REQUEST");
    strcpy_s(req.parentPhone, sizeof(req.parentPhone), users[userIndex].phone);

    strcpy_s(req.phone, sizeof(req.phone), users[userIndex].phone);
    strcpy_s(req.password, sizeof(req.password), users[userIndex].password);

    req.groupCount = static_cast<int>(selectedGroups.size());

    for (int i = 0; i < req.groupCount; ++i) {
        req.groupIds[i] = selectedGroups[i];
    }

    req.processed = false;
    req.joinOnly = true;

    joinRequests.push_back(req);

    cout << "Request submitted successfully! Waiting for admin approval.\n";
}

void DanceStudioApp::showJoinRequests() {
    cout << "\n=== JOIN REQUESTS ===\n";

    bool found = false;
    for (size_t i = 0; i < joinRequests.size(); ++i) {
        if (joinRequests[i].processed) continue;

        found = true;
        cout << "Request ID: " << joinRequests[i].id << "\n";
        cout << "Name: " << joinRequests[i].firstName << " " << joinRequests[i].lastName << "\n";
        cout << "Age: " << joinRequests[i].age << "\n";
        cout << "Experience: " << joinRequests[i].experience << "\n";

        if (strlen(joinRequests[i].parentPhone) > 0) {
            cout << "Parent phone: " << joinRequests[i].parentPhone << "\n";
        }

        cout << "Requested groups:\n";
        for (int j = 0; j < joinRequests[i].groupCount; ++j) {
            int gi = findGroupIndexById(joinRequests[i].groupIds[j]);
            if (gi != -1) {
                cout << "- " << groups[gi].name << "\n";
            }
        }

        cout << "-----------------------------\n";
    }

    if (!found) {
        cout << "No pending join requests.\n";
        return;
    }

    cout << "\nEnter request ID to process (0 to back): ";
    int requestId = readInt();

    if (requestId == 0) return;

    int requestIndex = -1;
    for (size_t i = 0; i < joinRequests.size(); ++i) {
        if (joinRequests[i].id == requestId && !joinRequests[i].processed) {
            requestIndex = static_cast<int>(i);
            break;
        }
    }

    if (requestIndex == -1) {
        cout << "Request not found.\n";
        return;
    }

    cout << "1. Approve\n";
    cout << "2. Reject\n";
    cout << "Choose: ";
    int action = readInt();

    if (action == 1) {
        JoinRequest& r = joinRequests[requestIndex];

        int userId = findUserIdByPhone(r.phone);
        int ui = findUserIndexById(userId);

        if (ui == -1) {
            cout << "User for this request not found.\n";
            return;
        }

        users[ui].status = 1;

        cout << "\nRequested groups:\n";
        for (int j = 0; j < r.groupCount; ++j) {
            int gi = findGroupIndexById(r.groupIds[j]);
            if (gi != -1) {
                cout << groups[gi].id << ". " << groups[gi].name << "\n";
            }
        }

        cout << "How many groups do you approve for this dancer? ";
        int approvedCount = readInt();

        for (int j = 0; j < approvedCount; ++j) {
            cout << "Enter approved group ID: ";
            int groupId = readInt();
            assignUserToGroup(users[ui].id, groupId);
        }

        r.processed = true;
        cout << "Request approved.\n";
    }
    else if (action == 2) {
        JoinRequest& r = joinRequests[requestIndex];

        int userId = findUserIdByPhone(r.phone);
        int ui = findUserIndexById(userId);

        if (ui != -1) {
            users[ui].status = 2;
        }

        r.processed = true;
        cout << "Request rejected.\n";
    }
    else {
        cout << "Invalid action.\n";
    }
}

std::string DanceStudioApp::getPendingJoinRequestsText() const
{
    std::stringstream ss;
    ss << "=== JOIN GROUP REQUESTS ===\n\n";

    for (const JoinRequest& r : joinRequests) {
        if (r.processed) continue;
        if (!r.joinOnly) continue;

        ss << "Request ID: " << r.id << "\n";
        ss << "Dancer: " << r.firstName << "\n";
        ss << "Phone: " << r.phone << "\n";

        ss << "Requested groups:\n";
        if (r.waitingList) {
            ss << "[WAITING LIST]\n";
        }
        for (int i = 0; i < r.groupCount; ++i) {
            int gi = findGroupIndexById(r.groupIds[i]);
            ss << "- " << (gi == -1 ? "Unknown group" : groups[gi].name);
            ss << " (ID " << r.groupIds[i] << ")\n";
        }

        ss << "\n-----------------------------\n\n";
    }

    std::string result = ss.str();
    return result == "=== JOIN GROUP REQUESTS ===\n\n"
        ? "No pending join requests."
        : result;
}

bool DanceStudioApp::submitJoinRequestFromUi(
    int userIndex,
    const std::vector<int>& groupIds
)
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size()))
        return false;

    if (groupIds.empty())
        return false;

    JoinRequest req = {};

    req.id = nextJoinRequestId();

    strcpy_s(req.firstName,
        sizeof(req.firstName),
        users[userIndex].name);

    strcpy_s(req.lastName,
        sizeof(req.lastName),
        "");

    req.age = 0;

    strcpy_s(req.experience,
        sizeof(req.experience),
        "JOIN_GROUP_REQUEST");

    strcpy_s(req.parentPhone,
        sizeof(req.parentPhone),
        users[userIndex].phone);

    strcpy_s(req.phone,
        sizeof(req.phone),
        users[userIndex].phone);

    strcpy_s(req.password,
        sizeof(req.password),
        users[userIndex].password);

    req.groupCount = 0;

    for (int i = 0; i < static_cast<int>(groupIds.size()); ++i) {
        int groupId = groupIds[i];

        int gi = findGroupIndexById(groupId);

        if (gi == -1 || groups[gi].closed) {
            continue;
        }

        if (std::string(groups[gi].name) == "Advanced Technique") {
            continue;
        }

        int currentCount = 0;

        for (const User& u : users) {
            for (int j = 0; j < u.groupCount; ++j) {
                if (u.groupIds[j] == groupId) {
                    currentCount++;
                }
            }
        }

        if (currentCount >= groups[gi].capacity) {
            req.waitingList = true;
        }

        if (req.groupCount >= MAX_REQUEST_GROUPS) {
            break;
        }

        req.groupIds[req.groupCount] = groupId;
        req.groupCount++;
    }

    if (req.groupCount == 0) {
        return false;
    }

    req.processed = false;
    req.joinOnly = true;

    joinRequests.push_back(req);

    return true;
}

bool DanceStudioApp::approveJoinRequestFromUi(int requestId, const std::vector<int>& approvedGroupIds)
{
    if (approvedGroupIds.empty()) {
        return false;
    }

    for (JoinRequest& r : joinRequests) {
        if (r.id == requestId && !r.processed && r.joinOnly) {

            int ui = -1;

            for (size_t i = 0; i < users.size(); ++i) {
                if (strcmp(users[i].phone, r.phone) == 0) {
                    ui = static_cast<int>(i);
                    break;
                }
            }

            if (ui == -1) {
                return false;
            }

            for (int approvedGroupId : approvedGroupIds) {
                bool wasRequested = false;

                for (int i = 0; i < r.groupCount; ++i) {
                    if (r.groupIds[i] == approvedGroupId) {
                        wasRequested = true;
                        break;
                    }
                }

                int gi = findGroupIndexById(approvedGroupId);

                if (wasRequested && gi != -1 && !groups[gi].closed) {
                    assignUserToGroup(users[ui].id, approvedGroupId);

                    std::string approvedGroupName = groups[gi].name;

                    if (approvedGroupName == "Show Group" ||
                        approvedGroupName == "Heels Advanced")
                    {
                        for (const Group& g : groups)
                        {
                            if (std::string(g.name) == "Advanced Technique")
                            {
                                assignUserToGroup(users[ui].id, g.id);
                                break;
                            }
                        }
                    }
                }
            }

            r.processed = true;
            saveAll();
            return true;
        }
    }

    return false;
}

bool DanceStudioApp::rejectJoinRequestFromUi(int requestId)
{
    for (JoinRequest& r : joinRequests) {

        if (r.id == requestId && !r.processed) {

            r.processed = true;

            saveAll();

            return true;
        }
    }

    return false;
}
std::string DanceStudioApp::getPendingRegistrationRequestsText() const
{
    std::stringstream ss;
    ss << "=== REGISTRATION REQUESTS ===\n\n";

    for (const JoinRequest& r : joinRequests) {
        if (r.processed) continue;
        if (r.joinOnly) continue;

        ss << "Request ID: " << r.id << "\n";
        ss << "Name: " << r.firstName << " " << r.lastName << "\n";
        ss << "Age: " << r.age << "\n";
        ss << "Phone: " << r.phone << "\n";
        ss << "Parent phone: " << r.parentPhone << "\n";
        ss << "Experience: " << r.experience << "\n";

        ss << "Requested groups:\n";
        if (r.waitingList) {
            ss << "[WAITING LIST]\n";
        }
        for (int i = 0; i < r.groupCount; ++i) {
            int gi = findGroupIndexById(r.groupIds[i]);
            ss << "- " << (gi == -1 ? "Unknown group" : groups[gi].name);
            ss << " (ID " << r.groupIds[i] << ")\n";
        }

        ss << "\n-----------------------------\n\n";
    }

    std::string result = ss.str();
    return result == "=== REGISTRATION REQUESTS ===\n\n"
        ? "No pending registration requests."
        : result;
}

bool DanceStudioApp::approveRegistrationRequestFromUi(int requestId, const std::vector<int>& approvedGroupIds)
{
    if (approvedGroupIds.empty()) {
        return false;
    }

    for (JoinRequest& r : joinRequests) {
        if (r.id == requestId && !r.processed && !r.joinOnly) {

            std::string fullName = std::string(r.firstName) + " " + std::string(r.lastName);

            int userId = addUserRecord(
                fullName,
                r.phone,
                r.password,
                ROLE_DANCER,
                ""
            );

            int ui = findUserIndexById(userId);

            if (ui != -1) {
                users[ui].status = 1;
            }

            for (int approvedGroupId : approvedGroupIds) {
                bool wasRequested = false;

                for (int i = 0; i < r.groupCount; ++i) {
                    if (r.groupIds[i] == approvedGroupId) {
                        wasRequested = true;
                        break;
                    }
                }

                int gi = findGroupIndexById(approvedGroupId);

                if (wasRequested && gi != -1 && !groups[gi].closed) {
                    assignUserToGroup(userId, approvedGroupId);

                    std::string approvedGroupName = groups[gi].name;

                    if (approvedGroupName == "Show Group" ||
                        approvedGroupName == "Heels Advanced")
                    {
                        for (const Group& g : groups)
                        {
                            if (std::string(g.name) == "Advanced Technique")
                            {
                                assignUserToGroup(userId, g.id);
                                break;
                            }
                        }
                    }
                }
            }

            r.processed = true;
            saveAll();
            return true;
        }
    }

    return false;
}

bool DanceStudioApp::rejectRegistrationRequestFromUi(int requestId)
{
    for (JoinRequest& r : joinRequests) {
        if (r.id == requestId && !r.processed && !r.joinOnly) {
            r.processed = true;
            saveJoinRequests();
            return true;
        }
    }

    return false;
}

std::string DanceStudioApp::getWaitlistRequestsText() const
{
    std::stringstream ss;

    ss << "WAITLIST REQUESTS\n\n";

    for (const JoinRequest& r : joinRequests) {
        if (r.processed || !r.waitingList)
            continue;

        ss << "Request ID: " << r.id << "\n";
        ss << "Name: " << r.firstName << " " << r.lastName << "\n";
        ss << "Phone: " << r.phone << "\n";
        ss << "Groups:\n";

        for (int i = 0; i < r.groupCount; ++i) {
            int gi = findGroupIndexById(r.groupIds[i]);

            ss << "- ";
            ss << (gi == -1 ? "Unknown group" : groups[gi].name);
            ss << " (ID " << r.groupIds[i] << ")\n";
        }

        ss << "\n-----------------------------\n\n";
    }

    std::string result = ss.str();

    return result == "WAITLIST REQUESTS\n\n"
        ? "No waitlist requests."
        : result;
}

bool DanceStudioApp::approveWaitlistRequestFromUi(int requestId)
{
    for (JoinRequest& r : joinRequests) {
        if (r.id == requestId && !r.processed && r.waitingList) {

            int userId = findUserIdByPhone(r.phone);

            if (userId == -1) {
                std::string fullName = std::string(r.firstName) + " " + std::string(r.lastName);

                userId = addUserRecord(
                    fullName,
                    r.phone,
                    r.password,
                    ROLE_DANCER,
                    ""
                );
            }

            bool addedAny = false;

            for (int i = 0; i < r.groupCount; ++i) {
                if (assignUserToGroup(userId, r.groupIds[i])) {
                    addedAny = true;
                }
            }

            if (!addedAny) {
                return false;
            }

            r.processed = true;
            saveAll();
            return true;
        }
    }

    return false;
}
