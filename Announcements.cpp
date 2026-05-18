#include "DanceStudioApp.h"
#include <sstream>

std::string DanceStudioApp::getAnnouncementsText() const
{
    std::stringstream ss;

    ss << "========== ANNOUNCEMENTS ==========\n\n";

    if (announcements.empty()) {
        return "No announcements.";
    }

    for (const Announcement& a : announcements)
    {
        ss << "ID: " << a.id << "\n";
        ss << "Date: " << a.date << "\n";
        ss << "Title: " << a.title << "\n";
        ss << a.text << "\n";

        ss << "\n-----------------------------\n\n";
    }

    return ss.str();
}