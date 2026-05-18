#pragma once

#include <vector>
#include <string>
#include <ctime>
#include "Models.h"

class DanceStudioApp {
private:
    std::vector<User> users;
    std::vector<Group> groups;
    std::vector<Session> sessions;
    std::vector<Membership> memberships;
    std::vector<Event> events;
    std::vector<Absence> absences;
    std::vector<JoinRequest> joinRequests;

    StudioInfo studioInfo{};

    const std::string studioInstagram = "https://instagram.com/msdancegroup.riga";
    const std::string studioTikTok = "https://tiktok.com/@msdancegroup.riga";
    const std::string paymentLink = "https://internetbank.example.com/studio-payment";

public:
    void run();

    void initialize();
    int loginWithPhonePassword(const std::string& phone, const std::string& password);
    std::string getUserNameByIndex(int userIndex) const;
    int getUserRoleByIndex(int userIndex) const;

    std::string getGroupsTextForUser(int userIndex) const;
    std::string getWeeklyScheduleText() const;
    std::string getMembershipsTextForUser(int userIndex) const;
    std::string getStudioInfoText() const;
    std::string getEventsTextForUser(int userIndex, bool onlyMine) const;

    std::string filterUsersByRoleText(int role) const;
    std::string filterGroupsByCoachText(int coachUserId) const;
    std::string filterEventsByTypeText(int eventType) const;

    std::string sortUsersByNameText() const;
    std::string sortEventsByDateText() const;
    std::string sortEventsByTitleText() const;

    std::string getSummaryText() const;

    bool deleteEventById(int eventId);
    bool addEventFromUi(const std::string& title, int date, int time, int type, const std::string& note);

    std::string searchEventsByTitleText(const std::string& keyword) const;
    std::string searchUsersByNameText(const std::string& keyword) const;
    std::string searchGroupsByNameText(const std::string& keyword) const;
    std::string filterActiveMembershipsText() const;

    bool registerDancerFromUi(
        const std::string& fullName,
        const std::string& phone,
        const std::string& password,
        int age,
        const std::string& parentPhone,
        const std::string& experience,
        const std::vector<int>& groupIds
    );
    bool addUserToGroupFromUi(int userId, int groupId);

    std::string getCoachAbsencesText(int coachUserIndex) const;
    std::string getSessionsTextForUser(int userIndex) const;
    bool submitAbsenceFromUi(int userIndex, int sessionId, const std::string& reason);

    std::string getPendingUsersText() const;
    bool approveUserFromUi(int userId);
    bool rejectUserFromUi(int userId);
    bool addSessionFromUi(int groupId,
        int dayOfWeek,
        int time,
        int duration,
        const std::string& note
    );
    bool cancelSessionFromUi(int sessionId);
    std::string getAllSessionsText() const;

    std::string getMembershipStatusText(int userIndex) const;
    bool buyMembershipFromUi(int userIndex, int classesTotal);

    bool addCoachFromUi(const std::string& name, const std::string& phone, const std::string& password);
    bool deleteUserFromUi(int userId);
    bool rescheduleSessionFromUi(int sessionId, int newDate, int newTime);

    std::string getCoachSessionsText(int coachUserIndex) const;
    bool editSessionNoteFromUi(int sessionId, const std::string& note);
    std::string getGroupDancersText(int groupId) const;
    bool updateStudioDescriptionFromUi(const std::string& text);
    bool updateStudioRulesFromUi(const std::string& text);
    bool updateStudioInstagramFromUi(const std::string& link);
    bool updateStudioTikTokFromUi(const std::string& link);
    std::string getAllGroupsText() const;
    bool renameGroupFromUi(int groupId, const std::string& newName);
    std::string getAllMembershipsText() const;
    std::string getActiveMembershipsText() const;
    std::string getExpiredMembershipsText() const;
    bool activateMembershipFromUi(int membershipId);
    bool addStudioExtraInfoLinkFromUi(const std::string& link, const std::string& note);
    std::string getAvailableGroupsForJoinText() const;
    std::string getPendingJoinRequestsText() const;
    bool approveJoinRequestFromUi(int requestId, const std::vector<int>& approvedGroupIds);
    bool rejectJoinRequestFromUi(int requestId);
    bool submitJoinRequestFromUi(int userIndex, const std::vector<int>& groupIds);
    std::string getPendingRegistrationRequestsText() const;
    int findGroupIdByName(const std::string& name) const;
    bool approveRegistrationRequestFromUi(int requestId, const std::vector<int>& approvedGroupIds);
    bool rejectRegistrationRequestFromUi(int requestId);
    std::vector<std::string> getAvailableGroupNamesForUi() const;
    bool addUserToEventFromUi(int eventId, int userId);
    bool addGroupToEventFromUi(int eventId, int groupId);
    bool addAllDancersToEventFromUi(int eventId);
    bool removeUserFromEventFromUi(int eventId, int userId);
    std::string getEventParticipantsText(int eventId) const;
    bool createGroupFromUi(
        const std::string& name,
        int coachId,
        int style,
        int minAge,
        int maxAge
    );
    bool removeDancerFromGroupFromUi(int userId, int groupId);
    bool setGroupClosedFromUi(int groupId, bool closed);
    int getCurrentUserId(int userIndex) const;
    std::string getDashboardStatsText() const;
    bool updateGroupDescriptionFromUi(int groupId, const std::string& description);
    bool updateGroupRulesFromUi(int groupId, const std::string& rules);
    int daysBetweenDates(int fromDate, int toDate) const;
    std::string getMembershipTypesText() const;
    std::string getStylesInfoText() const;
    bool updateStyleInfoFromUi(int styleNumber, const std::string& text);
    bool addCompetitionPhotoLinkFromUi(const std::string& link, const std::string& note);
    std::string getWaitlistRequestsText() const;
    bool approveWaitlistRequestFromUi(int requestId);
    bool markAttendanceFromUi(int userId);
    std::string getMembershipHistoryText(int userIndex) const;
    std::string getEventHistoryText(int userIndex) const;
    std::string getPublicStudioInfoText() const;
    std::string getStudioMediaText() const;

    std::string getAnnouncementsText() const;
    bool addAnnouncementFromUi(
        const std::string& title,
        const std::string& text
    );
    bool deleteAnnouncementFromUi(int announcementId);
    bool deleteCompetitionPhotoLinkFromUi(int index);
    bool deleteStudioExtraInfoLinkFromUi(int index);
    std::string getUserInstagramText(int userIndex) const;
    bool updateUserInstagramFromUi(int userIndex, const std::string& link);
    std::string getMonthlyCalendarText(int userIndex) const;
    std::string getCoachesInfoText() const;
    std::string getPaymentLinkText() const;
    std::vector<int> getSessionDancerIds(int sessionId) const;
    std::string getUserNameById(int userId) const;
    bool markAttendanceBatchFromUi(
        int sessionId,
        const std::vector<int>& presentIds
    );
    bool updateSeasonDatesFromUi(int startDate, int endDate);

private:
    // ---------- utility ----------
    static void copyText(char* destination, int size, const std::string& source);
    static bool isValidPhone(const std::string& phone);
    static bool isValidPassword(const std::string& password);
    static std::string toLowerText(std::string value);
    static int readInt();
    static double readDouble();
    static std::string readLine(const std::string& prompt);
    static bool readYesNo(const std::string& prompt);

    static int getCurrentDate();
    static int getCurrentTimeHHMM();
    static time_t toTimeValue(int date, int time);
    static time_t toTimeValueFromDateTime(long long dt);
    static long long buildDateTimeNumber(int date, int time);
    static int addDaysSimple(int date, int days);

    static const char* dayOfWeekToString(int day);
    static int nextMonthFirstDay(int date);

    static const char* roleToString(int role);
    static const char* membershipTypeToString(int type);
    static const char* eventTypeToString(int type);

    static double membershipPrice(int type);
    static int membershipClassesTotal(int type);
    static int membershipValidUntil(int purchaseDate, int type);

    static bool compareSessionDateTime(const Session& a, const Session& b);
    static bool compareEventDateTime(const Event& a, const Event& b);
    int dayOfWeekFromDate(int date) const;
    std::string formatPrice(double value) const;

    // ---------- ids ----------
    int nextUserId() const;
    int nextGroupId() const;
    int nextSessionId() const;
    int nextMembershipId() const;
    int nextEventId() const;
    int nextAbsenceId() const;
    int nextJoinRequestId() const;

    int maxIdUsers() const;
    int maxIdGroups() const;
    int maxIdSessions() const;
    int maxIdMemberships() const;
    int maxIdEvents() const;
    int maxIdAbsences() const;
    int maxIdJoinRequests() const;

    // ---------- persistence ----------
    void loadAll();
    void saveAll();

    void loadUsers();
    void saveUsers();
    void loadGroups();
    void saveGroups();
    void loadSessions();
    void saveSessions();
    void loadMemberships();
    void saveMemberships();
    void loadEvents();
    void saveEvents();
    void loadAbsences();
    void saveAbsences();
    void loadStudioInfo();
    void saveStudioInfo();
    void loadJoinRequests();
    void saveJoinRequests();

    // ---------- find helpers ----------
    int findUserIndexById(int id) const;
    int findUserIdByPhone(const std::string& phone) const;
    int findGroupIndexById(int id) const;
    int findSessionIndexById(int id) const;
    int findMembershipIndexById(int id) const;
    int findAbsenceIndexByUserAndSession(int userId, int sessionId) const;
    int findEventIndexById(int eventId) const;

    bool userInGroup(int userId, int groupId) const;
    bool eventAssignedToUser(const Event& eventItem, int userId) const;
    bool coachOwnsGroup(int coachUserId, int groupId) const;
    bool coachOwnsSession(int coachUserId, int sessionId) const;

    // ---------- seed ----------
    void seedDataIfNeeded();
    int addUserRecord(const std::string& name, const std::string& phone, const std::string& password, int role, const std::string& instagram);
    int addGroupRecord(const std::string& name, int coachUserId, int capacity,
        const std::string& description, const std::string& rules);
    int addSessionRecord(int groupId, int dayOfWeek, int time, int durationMin, const std::string& note, bool recurring = true);
    int addEventRecord(int type, const std::string& title, int date, int time, const std::string& note);

    bool assignUserToGroup(int userId, int groupId);
    bool assignUserToEvent(int userId, int eventId);

    // ---------- login ----------
    int login();
    void registerDancer();

    // ---------- menus ----------
    void dancerMenu(int userIndex);
    void coachMenu(int userIndex);
    void adminMenu(int userIndex);

    void adminUsersMenu();
    void adminGroupsMenu();
    void adminSessionsEventsMenu();
    void adminMembershipsMenu();
    void adminStudioInfoMenu();
    void adminCoachMenu(int adminUserId);

    // ---------- display ----------
    void showAllUsers() const;
    void showAllSessions();
    void showUserGroups(int userId) const;
    void showCoachSessions(int coachUserId);

    void showCalendarForUser(int userId, bool onlyMine, const std::string& styleFilter);
    void calendarFilterMenu(int userId);

    void showInfoSection() const;
    void showLevelDescriptions() const;
    void showFullStylesInfo();
    void showAvailableGroupsForRequests() const;
    void showWeeklyScheduleInfo() const;

    // ---------- join requests ----------
    void submitJoinRequest(int userIndex);
    void showJoinRequests();

    // ---------- membership ----------
    void membershipMenuForDancer(int userIndex);
    void showMembershipTypes() const;
    void showUserMemberships(int userId) const;
    void buyMembership(int userId);
    std::string getMembershipStatusText(const Membership& m) const;
    Membership* findActiveMembershipForUser(int userId, int date);
    void showAllMemberships() const;
    void activateMembershipInteractive();

    // ---------- absences ----------
    void submitAbsence(int userIndex);
    void showCoachAbsences(int coachUserId);

    // ---------- coach ----------
    void cancelCoachSession(int coachUserId);
    void rescheduleCoachSession(int coachUserId);

    // ---------- admin actions ----------
    void addUserInteractive(int role);
    void deleteUserInteractive();
    void removeUserFromGroupInteractive();

    void addGroupInteractive();
    void assignDancerToGroupInteractive();

    void addSessionInteractive();

    void addEventInteractive();
    void assignUserToEventInteractive();
    void addToEventMenu();
    void addGroupToEventInteractive();
    void addAllDancersToEventInteractive();
    void removeUserFromEventInteractive();
    void showEventParticipantsInteractive();

    void showEvents() const;
    void showGroups() const;
    void showUsersByRole(int role) const;
    void showCoachesAndAdmins() const;

    void editStudioInfo();

    std::vector<Announcement> announcements;
    int nextAnnouncementId() const;
    void loadAnnouncements();
    void saveAnnouncements();

};
