#include "DanceStudioApp.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstddef>
#include <ctime>

using namespace std; 

int addDaysToDateNumber(int date, int days)
{
    int year = date / 10000;
    int month = (date / 100) % 100;
    int day = date % 100;

    tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day + days;

    mktime(&t);

    return (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday;
}

int firstDayOfNextMonth(int date)
{
    int year = date / 10000;
    int month = (date / 100) % 100;

    month++;

    if (month > 12) {
        month = 1;
        year++;
    }

    return year * 10000 + month * 100 + 1;
}

std::string DanceStudioApp::getMembershipsTextForUser(int userIndex) const {
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int userId = users[userIndex].id;
    std::string result;

    for (size_t i = 0; i < memberships.size(); ++i) {
        if (memberships[i].userId == userId) {
            result += "Membership ID: " + std::to_string(memberships[i].id) + "\n";
            result += "Type: ";
            result += membershipTypeToString(memberships[i].type);
            result += "\nPrice: " + std::to_string(memberships[i].price) + " EUR\n";
            result += "Purchase date: " + std::to_string(memberships[i].purchaseDate) + "\n";
            result += "Valid until: " + std::to_string(memberships[i].validUntil) + "\n";

            if (memberships[i].classesTotal == 0) {
                result += "Remaining classes: Unlimited\n";
            }
            else {
                result += "Remaining classes: " +
                    std::to_string(memberships[i].classesTotal - memberships[i].classesUsed) + "\n";
            }

            result += "Status: " + getMembershipStatusText(memberships[i]) + "\n";
            result += "-----------------------------\n";
        }
    }

    if (result.empty()) {
        result = "No memberships found.";
    }

    return result;
}

void DanceStudioApp::membershipMenuForDancer(int userIndex) {
    while (true) {
        cout << "\n=== MEMBERSHIP SECTION ===\n";
        cout << "1. Show membership types\n";
        cout << "2. Show my memberships\n";
        cout << "3. Buy membership\n";
        cout << "0. Back\n";
        cout << "Choose: ";

        int choice = readInt();
        switch (choice) {
        case 1: showMembershipTypes(); break;
        case 2: showUserMemberships(users[userIndex].id); break;
        case 3: buyMembership(users[userIndex].id); break;
        case 0: return;
        default: cout << "Invalid choice.\n";
        }
    }
}

void DanceStudioApp::showMembershipTypes() const {
    cout << "\n=== MEMBERSHIP TYPES ===\n";
    cout << "1. Single Visit - 15 EUR\n";
    cout << "2. 4 Classes - 50 EUR\n";
    cout << "3. 8 Classes - 80 EUR\n";
    cout << "4. 12 Classes - 90 EUR\n";
    cout << "5. 16 Classes - 110 EUR\n";
    cout << "6. Unlimited - 120 EUR\n\n";
    cout << "Rules:\n";
    cout << "- 4/8/12/16 memberships are valid for 5 weeks from purchase date.\n";
    cout << "- Unlimited membership is valid from the 1st day of the month to the 1st day of the next month.\n";
}

void DanceStudioApp::showUserMemberships(int userId) const {
    bool found = false;
    cout << "\n=== MY MEMBERSHIPS ===\n";
    for (size_t i = 0; i < memberships.size(); ++i) {
        if (memberships[i].userId == userId) {
            found = true;
            cout << "Membership ID: " << memberships[i].id << "\n";
            cout << "Type: " << membershipTypeToString(memberships[i].type) << "\n";
            cout << "Price: " << fixed << setprecision(2) << memberships[i].price << " EUR\n";
            cout << "Purchase date: " << memberships[i].purchaseDate << "\n";
            cout << "Valid until: " << memberships[i].validUntil << "\n";
            if (memberships[i].classesTotal == 0) {
                cout << "Remaining classes: Unlimited\n";
            }
            else {
                cout << "Remaining classes: " << (memberships[i].classesTotal - memberships[i].classesUsed) << "\n";
            }
            cout << "Status: " << getMembershipStatusText(memberships[i]) << "\n";
            cout << "Payment link: " << memberships[i].paymentLink << "\n";
            cout << "-----------------------------\n";
        }
    }
    if (!found) cout << "No memberships found.\n";
}

void DanceStudioApp::buyMembership(int userId) {
    for (size_t i = 0; i < memberships.size(); ++i) {
        if (memberships[i].userId == userId) {
            if (memberships[i].active || !memberships[i].active) {
                int today = getCurrentDate();

                bool notFinishedByDate = memberships[i].validUntil >= today;
                bool notFinishedByClasses =
                    (memberships[i].classesTotal == 0) ||
                    (memberships[i].classesUsed < memberships[i].classesTotal);

                if (notFinishedByDate && notFinishedByClasses) {
                    cout << "You already have an active or pending membership.\n";
                    return;
                }
            }
        }
    }

    showMembershipTypes();
    cout << "Choose membership type: ";
    int type = readInt();

    if (type < PASS_SINGLE || type > PASS_UNLIMITED) {
        cout << "Invalid membership type.\n";
        return;
    }

    int purchaseDate = getCurrentDate();

    Membership m;
    m.id = nextMembershipId();
    m.userId = userId;
    m.type = type;
    m.purchaseDate = purchaseDate;
    m.validUntil = membershipValidUntil(purchaseDate, type);
    m.classesTotal = membershipClassesTotal(type);
    m.classesUsed = 0;
    m.price = membershipPrice(type);
    m.active = false;
    copyText(m.paymentLink, MAX_LINK, paymentLink);

    memberships.push_back(m);

    cout << "\nMembership request created.\n";
    cout << "Type: " << membershipTypeToString(type) << "\n";
    cout << "Price: " << fixed << setprecision(2) << m.price << " EUR\n";
    cout << "Payment link: " << m.paymentLink << "\n";
    cout << "After payment, the administrator will activate your membership.\n";
}

string DanceStudioApp::getMembershipStatusText(const Membership& m) const {
    int today = getCurrentDate();

    if (!m.active) {
        return "Pending activation";
    }

    if (m.validUntil < today) {
        return "Expired";
    }

    if (m.classesTotal != 0 && m.classesUsed >= m.classesTotal) {
        return "Expired";
    }

    if (m.classesTotal == 0) {
        int oneDayBefore = addDaysSimple(m.validUntil, -1);
        if (today >= oneDayBefore && today <= m.validUntil) {
            return "Reminder: 1 day left";
        }
        return "Active";
    }

    int remaining = m.classesTotal - m.classesUsed;
    if (remaining <= 1) {
        return "Reminder: 1 class left";
    }

    return "Active";
}

Membership* DanceStudioApp::findActiveMembershipForUser(int userId, int date) {
    for (size_t i = 0; i < memberships.size(); ++i) {
        if (memberships[i].userId != userId) continue;
        if (!memberships[i].active) continue;
        if (memberships[i].validUntil < date) continue;
        if (memberships[i].classesTotal != 0 && memberships[i].classesUsed >= memberships[i].classesTotal) continue;
        return &memberships[i];
    }
    return NULL;
}

void DanceStudioApp::showAllMemberships() const {
    if (memberships.empty()) {
        cout << "No memberships found.\n";
        return;
    }

    cout << left
        << setw(5) << "ID"
        << setw(8) << "User"
        << setw(16) << "Type"
        << setw(12) << "Purchased"
        << setw(12) << "ValidUntil"
        << setw(8) << "Used"
        << setw(8) << "Total"
        << setw(10) << "Price"
        << setw(20) << "Status"
        << "\n";

    cout << string(105, '-') << "\n";

    for (size_t i = 0; i < memberships.size(); ++i) {
        cout << left
            << setw(5) << memberships[i].id
            << setw(8) << memberships[i].userId
            << setw(16) << membershipTypeToString(memberships[i].type)
            << setw(12) << memberships[i].purchaseDate
            << setw(12) << memberships[i].validUntil
            << setw(8) << memberships[i].classesUsed
            << setw(8) << memberships[i].classesTotal
            << setw(10) << fixed << setprecision(2) << memberships[i].price
            << setw(20) << getMembershipStatusText(memberships[i])
            << "\n";
    }
}

std::string DanceStudioApp::getAllMembershipsText() const
{
    std::string result = "========== MEMBERSHIPS ==========\n\n";

    int today = getCurrentDate();
    bool found = false;

    // 1. Pending first
    for (const Membership& m : memberships)
    {
        if (m.active)
            continue;

        int ui = findUserIndexById(m.userId);

        result += "Membership ID: " + std::to_string(m.id) + "\n";
        result += "User: ";
        result += (ui == -1 ? "Unknown" : users[ui].name);
        result += "\nType: ";
        result += membershipTypeToString(m.type);
        result += "\nPrice: ";
        result += formatPrice(m.price);
        result += " EUR\n";
        result += "Purchase date: " + std::to_string(m.purchaseDate) + "\n";
        result += "Valid until: " + std::to_string(m.validUntil) + "\n";
        result += "Status: PENDING ACTIVATION\n";
        result += "-----------------------------\n\n";

        found = true;
    }

    // 2. Active, not expired
    for (const Membership& m : memberships)
    {
        if (!m.active)
            continue;

        if (m.validUntil < today)
            continue;

        if (m.classesTotal != 0 && m.classesUsed >= m.classesTotal)
            continue;

        int ui = findUserIndexById(m.userId);

        result += "Membership ID: " + std::to_string(m.id) + "\n";
        result += "User: ";
        result += (ui == -1 ? "Unknown" : users[ui].name);
        result += "\nType: ";
        result += membershipTypeToString(m.type);
        result += "\nPrice: ";
        result += formatPrice(m.price);
        result += " EUR\n";
        result += "Purchase date: " + std::to_string(m.purchaseDate) + "\n";
        result += "Valid until: " + std::to_string(m.validUntil) + "\n";

        if (m.classesTotal == 0) {
            result += "Classes: Unlimited\n";
        }
        else {
            result += "Classes: ";
            result += std::to_string(m.classesUsed);
            result += "/";
            result += std::to_string(m.classesTotal);
            result += "\n";
        }

        result += "Status: ACTIVE\n";
        result += "-----------------------------\n\n";

        found = true;
    }

    return found ? result : "No active or pending memberships.";
}

void DanceStudioApp::activateMembershipInteractive() {
    showAllMemberships();
    cout << "Enter membership ID to activate: ";
    int id = readInt();

    int mi = findMembershipIndexById(id);
    if (mi == -1) {
        cout << "Membership not found.\n";
        return;
    }

    memberships[mi].active = true;
    cout << "Membership activated.\n";
}

std::string DanceStudioApp::getMembershipStatusText(int userIndex) const
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int userId = users[userIndex].id;

    std::stringstream ss;

    int today = getCurrentDate();

    bool found = false;

    for (const Membership& m : memberships)
    {
        if (m.userId != userId) {
            continue;
        }

        found = true;

        ss << "Membership ID: " << m.id << "\n";

        ss << "Type: ";

        if (m.type == PASS_4)
            ss << "4 Classes\n";
        else if (m.type == PASS_8)
            ss << "8 Classes\n";
        else if (m.type == PASS_UNLIMITED)
            ss << "Unlimited\n";
        else
            ss << "Unknown\n";

        ss << "Used classes: "
            << m.classesUsed
            << "/"
            << m.classesTotal
            << "\n";

        ss << "Valid until: " << m.validUntil << "\n";

        if (!m.active)
        {
            ss << "Status: Pending activation\n";
        }
        else if (m.validUntil < today)
        {
            ss << "Status: Expired\n";
        }
        else
        {
            int left = m.classesTotal - m.classesUsed;

            if (left == 1)
            {
                ss << "Status: Active (1 class left)\n";
            }
            else
            {
                ss << "Status: Active\n";
            }
        }

        ss << "\n-----------------------------\n\n";
    }

    if (!found) {
        return "No memberships found.";
    }

    return ss.str();
}

bool DanceStudioApp::buyMembershipFromUi(int userIndex, int classesTotal)
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return false;
    }

    int userId = users[userIndex].id;

    int today = getCurrentDate();

    for (const Membership& old : memberships) {
        if (old.userId != userId)
            continue;

        if (!old.active)
            continue;

        if (old.validUntil < today)
            continue;

        if (old.classesTotal != 0 && old.classesUsed >= old.classesTotal)
            continue;

        return false;
    }

    Membership m = {};

    m.id = memberships.empty() ? 1 : memberships.back().id + 1;
    m.userId = userId;
    m.purchaseDate = today;
    m.classesUsed = 0;
    m.active = false; // pending until admin activates

    if (classesTotal == 0) {

        // unlimited
        m.type = PASS_UNLIMITED;
        m.classesTotal = 0;
        m.validUntil = firstDayOfNextMonth(today);
        m.price = 120.0;
    }
    else {

        if (classesTotal == 1)
            m.type = PASS_SINGLE;
        else if (classesTotal == 4)
            m.type = PASS_4;
        else if (classesTotal == 8)
            m.type = PASS_8;
        else if (classesTotal == 12)
            m.type = PASS_12;
        else if (classesTotal == 16)
            m.type = PASS_16;
        else
            m.type = PASS_8; // fallback

        m.classesTotal = classesTotal;

        // 5 weeks
        m.validUntil = addDaysToDateNumber(today, 35);

        if (classesTotal == 1)
            m.price = 15.0;
        else if (classesTotal == 4)
            m.price = 45.0;
        else if (classesTotal == 8)
            m.price = 80.0;
        else if (classesTotal == 12)
            m.price = 110.0;
        else if (classesTotal == 16)
            m.price = 135.0;
        else
            m.price = classesTotal * 10.0;
    }

    copyText(m.paymentLink, MAX_LINK, paymentLink);
    memberships.push_back(m);
    saveMemberships();

    return true;
}

std::string DanceStudioApp::getActiveMembershipsText() const
{
    std::string result;

    for (const Membership& m : memberships) {
        if (m.active) {
            int ui = findUserIndexById(m.userId);

            result += "Membership ID: " + std::to_string(m.id);
            result += " | User: ";
            result += (ui == -1 ? "Unknown" : users[ui].name);
            result += " | Valid until: " + std::to_string(m.validUntil);
            result += "\n";
        }
    }

    return result.empty() ? "No active memberships." : result;
}

std::string DanceStudioApp::getExpiredMembershipsText() const
{
    int today = getCurrentDate();
    std::string result;

    for (const Membership& m : memberships) {
        if (m.validUntil < today) {
            int ui = findUserIndexById(m.userId);

            result += "Membership ID: " + std::to_string(m.id);
            result += " | User: ";
            result += (ui == -1 ? "Unknown" : users[ui].name);
            result += " | Expired: " + std::to_string(m.validUntil);
            result += "\n";
        }
    }

    return result.empty() ? "No expired memberships." : result;
}

bool DanceStudioApp::activateMembershipFromUi(int membershipId)
{
    for (Membership& m : memberships) {
        if (m.id == membershipId) {
            m.active = true;
            saveMemberships();
            return true;
        }
    }

    return false;
}

std::string DanceStudioApp::getMembershipTypesText() const
{
    return
        "MEMBERSHIP TYPES\n\n"
        "1. Single Visit - 15 EUR\n"
        "2. 4 Classes - 50 EUR\n"
        "3. 8 Classes - 80 EUR\n"
        "4. 12 Classes - 90 EUR\n"
        "5. 16 Classes - 110 EUR\n"
        "6. Unlimited - 120 EUR\n\n"
        "Rules:\n"
        "- 4/8/12/16 memberships are valid for 5 weeks from purchase date.\n"
        "- Unlimited membership is valid from the 1st day of the month to the 1st day of the next month.\n";
}

bool DanceStudioApp::markAttendanceFromUi(int userId)
{
    int ui = findUserIndexById(userId);

    if (ui == -1 || users[ui].role != ROLE_DANCER)
        return false;

    int today = getCurrentDate();

    for (Membership& m : memberships) {
        if (m.userId != userId)
            continue;

        if (!m.active)
            continue;

        if (m.validUntil < today)
            continue;

        if (m.classesTotal == 0) {
            saveMemberships();
            return true;
        }

        if (m.classesUsed >= m.classesTotal)
            continue;

        m.classesUsed++;

        saveMemberships();
        return true;
    }

    return false;
}

std::string DanceStudioApp::getMembershipHistoryText(int userIndex) const
{
    if (userIndex < 0 || userIndex >= static_cast<int>(users.size())) {
        return "User not found.";
    }

    int userId = users[userIndex].id;
    int today = getCurrentDate();

    std::string result = "MEMBERSHIP HISTORY\n\n";
    bool found = false;

    // ================= ACTIVE USABLE =================

    for (const Membership& m : memberships)
    {
        if (m.userId != userId)
            continue;

        if (!m.active)
            continue;

        bool expired =
            (m.validUntil < today) ||
            (m.classesTotal != 0 && m.classesUsed >= m.classesTotal);

        if (expired)
            continue;

        result += "Membership ID: ";
        result += std::to_string(m.id);

        result += "\nType: ";
        result += membershipTypeToString(m.type);

        result += "\nPrice: ";
        result += formatPrice(m.price);
        result += " EUR";

        result += "\nPurchase date: ";
        result += std::to_string(m.purchaseDate);

        result += "\nValid until: ";
        result += std::to_string(m.validUntil);

        if (m.classesTotal == 0) {
            result += "\nClasses: Unlimited";
        }
        else {
            result += "\nRemaining classes: ";
            result += std::to_string(m.classesTotal - m.classesUsed);
        }

        result += "\nStatus: ACTIVE";

        result += "\n-----------------------------\n\n";

        found = true;
    }

    // ================= PENDING =================

    for (const Membership& m : memberships)
    {
        if (m.userId != userId)
            continue;

        if (m.active)
            continue;

        result += "Membership ID: ";
        result += std::to_string(m.id);

        result += "\nType: ";
        result += membershipTypeToString(m.type);

        result += "\nPrice: ";
        result += formatPrice(m.price);
        result += " EUR";

        result += "\nPurchase date: ";
        result += std::to_string(m.purchaseDate);

        result += "\nValid until: ";
        result += std::to_string(m.validUntil);

        result += "\nStatus: PENDING ACTIVATION";

        if (strlen(m.paymentLink) > 0) {
            result += "\nPayment link: ";
            result += m.paymentLink;
        }

        result += "\n-----------------------------\n\n";

        found = true;
    }

    // ================= EXPIRED =================

    for (const Membership& m : memberships)
    {
        if (m.userId != userId)
            continue;

        if (!m.active)
            continue;

        bool expired =
            (m.validUntil < today) ||
            (m.classesTotal != 0 && m.classesUsed >= m.classesTotal);

        if (!expired)
            continue;

        result += "Membership ID: ";
        result += std::to_string(m.id);

        result += "\nType: ";
        result += membershipTypeToString(m.type);

        result += "\nPrice: ";
        result += formatPrice(m.price);
        result += " EUR";

        result += "\nPurchase date: ";
        result += std::to_string(m.purchaseDate);

        result += "\nValid until: ";
        result += std::to_string(m.validUntil);

        result += "\nStatus: EXPIRED";

        result += "\n-----------------------------\n\n";

        found = true;
    }

    if (!found)
        return "No memberships found.";

    return result;
}

std::string DanceStudioApp::getPaymentLinkText() const
{
    return paymentLink;
}
