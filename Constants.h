#pragma once

extern const char* USERS_FILE;
extern const char* GROUPS_FILE;
extern const char* SESSIONS_FILE;
extern const char* MEMBERSHIPS_FILE;
extern const char* EVENTS_FILE;
extern const char* ABSENCES_FILE;
extern const char* STUDIO_INFO_FILE;
extern const char* JOIN_REQUESTS_FILE;

const int MAX_NAME = 64;
const int MAX_PHONE = 100;
const int MAX_PASSWORD = 32;
const int MAX_LINK = 160;
const int MAX_TEXT = 220;
const int MAX_GROUPS_PER_USER = 12;
const int MAX_PARTICIPANTS = 80;
const int MAX_INFO_ITEMS = 20;
const int MAX_REQUEST_GROUPS = 10;
const int MAX_GROUPS = 50;

enum Role {
    ROLE_DANCER = 1,
    ROLE_COACH = 2,
    ROLE_ADMIN = 3
};

enum MembershipType {
    PASS_SINGLE = 1,
    PASS_4 = 2,
    PASS_8 = 3,
    PASS_12 = 4,
    PASS_16 = 5,
    PASS_UNLIMITED = 6
};

enum EventType {
    EVENT_COMPETITION = 1,
    EVENT_CONCERT = 2,
    EVENT_GENERAL = 3
};
