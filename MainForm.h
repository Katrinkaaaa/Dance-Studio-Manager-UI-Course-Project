#pragma once

#include "DanceStudioApp.h"
#include <msclr/marshal_cppstd.h>
#include <sstream>
#include <vector>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace msclr::interop;
using namespace Microsoft::VisualBasic;

namespace hz {

    public ref class MainForm : public Form
    {
    private:
        Label^ lblTitle;
        Label^ lblPhone;
        Label^ lblPassword;
        Label^ lblMessage;
        Label^ lblWelcome;

        TextBox^ txtPhone;
        TextBox^ txtPassword;
        RichTextBox^ txtOutput;
        ComboBox^ cmbTheme;

        Panel^ panelMainMenu;
        Panel^ panelSubMenu;
        Label^ lblSubMenuTitle;
        TextBox^ txtDeleteEventId;
        TextBox^ txtEventName;
        TextBox^ txtEventDate;

        bool darkTheme = false;
        bool loadingTheme = false;

        Panel^ panelRegister;
        TextBox^ txtRegName;
        TextBox^ txtRegPhone;
        TextBox^ txtRegPassword;
        TextBox^ txtRegExperience;
        Button^ btnRegister;
        Button^ btnBackToLogin;

        Button^ btnLogin;
        Button^ btnLogout;
        Button^ btnMyGroups;
        Button^ btnSchedule;
        Button^ btnMemberships;
        Button^ btnStudioInfo;
        Button^ btnEvents;
        Button^ btnAllEvents;
        Button^ btnDeleteEvent;
        Button^ btnAddEvent;
        Button^ btnGuestStudioInfo;
        Button^ btnGuestSchedule;
        Button^ btnGuestStyles;
        Button^ btnGuestGroups;

        TextBox^ txtRegAge;
        ComboBox^ cmbRegStyle;
        TextBox^ txtRegParentPhone;
        CheckedListBox^ clbRegStyles;
        CheckedListBox^ clbRegGroups;

        MenuStrip^ menu;
        ToolStripMenuItem^ menuData;
        ToolStripMenuItem^ menuSearch;

        Form^ attendanceForm;
        CheckedListBox^ attendanceList;
        int attendanceSessionId;

        DanceStudioApp* app;
        int currentUserIndex;

    public:
        MainForm()
        {
            app = new DanceStudioApp();
            app->initialize();
            currentUserIndex = -1;

            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            delete app;
        }

    private:
        void InitializeComponent()
        {
            this->Controls->Clear();

            this->Text = L"Dance Studio";
            this->Size = Drawing::Size(520, 420);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            lblTitle = gcnew Label();
            lblTitle->Text = L"MS Dance Studio Login";
            lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
            lblTitle->AutoSize = true;
            lblTitle->Location = Point(80, 55);

            lblPhone = gcnew Label();
            lblPhone->Text = L"Phone:";
            lblPhone->Location = Point(80, 105);
            lblPhone->AutoSize = true;

            txtPhone = gcnew TextBox();
            txtPhone->Location = Point(180, 100);
            txtPhone->Width = 190;

            lblPassword = gcnew Label();
            lblPassword->Text = L"Password:";
            lblPassword->Location = Point(80, 145);
            lblPassword->AutoSize = true;

            txtPassword = gcnew TextBox();
            txtPassword->Location = Point(180, 140);
            txtPassword->Width = 190;
            txtPassword->UseSystemPasswordChar = true;

            btnLogin = gcnew Button();
            btnLogin->Text = L"Login";
            btnLogin->Location = Point(180, 190);
            btnLogin->Size = Drawing::Size(190, 40);
            btnLogin->Click += gcnew EventHandler(this, &MainForm::btnLogin_Click);

            btnRegister = gcnew Button();
            btnRegister->Text = L"Register";
            btnRegister->Location = Point(180, 240);
            btnRegister->Size = Drawing::Size(190, 35);
            btnRegister->Click += gcnew EventHandler(this, &MainForm::showRegisterScreen);

            this->Controls->Add(btnRegister);

            lblMessage = gcnew Label();
            lblMessage->Location = Point(80, 300);
            lblMessage->Size = Drawing::Size(330, 40);

            cmbTheme = gcnew ComboBox();
            cmbTheme->Location = Point(330, 15);
            cmbTheme->Size = Drawing::Size(110, 25);
            cmbTheme->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbTheme->Items->Add(L"Light");
            cmbTheme->Items->Add(L"Dark");
            cmbTheme->SelectedIndex = darkTheme ? 1 : 0;
            cmbTheme->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::themeChanged);

           
            this->Controls->Add(lblTitle);
            this->Controls->Add(lblPhone);
            this->Controls->Add(txtPhone);
            this->Controls->Add(lblPassword);
            this->Controls->Add(txtPassword);
            this->Controls->Add(btnLogin);
            this->Controls->Add(lblMessage);
            this->Controls->Add(cmbTheme);

            applyThemeToAll();
        }

        // Shows main menu after successful login
        void showMainMenu(int userIndex)
        {
            currentUserIndex = userIndex;
            int role = app->getUserRoleByIndex(userIndex);

            this->Controls->Clear();
            this->Size = Drawing::Size(1280, 650);

            int xMain = 40;
            int yMain = 120;
            int xSub = 345;
            int ySub = 120;
            int gap = 55;

            System::Drawing::Size mainBtnSize = Drawing::Size(230, 42);

            std::string name = app->getUserNameByIndex(userIndex);
            String^ managedName = gcnew String(name.c_str());

            lblWelcome = gcnew Label();
            lblWelcome->Text = L"Dashboard - " + managedName;
            lblWelcome->Font = gcnew Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
            lblWelcome->AutoSize = true;
            lblWelcome->Location = Point(40, 55);
            this->Controls->Add(lblWelcome);

            loadingTheme = true;

            cmbTheme = gcnew ComboBox();
            cmbTheme->Location = Point(330, 15);
            cmbTheme->Size = Drawing::Size(110, 25);
            cmbTheme->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbTheme->Items->Add(L"Light");
            cmbTheme->Items->Add(L"Dark");
            cmbTheme->SelectedIndex = darkTheme ? 1 : 0;
            cmbTheme->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::themeChanged);

            loadingTheme = false;
            this->Controls->Add(cmbTheme);

            panelMainMenu = gcnew Panel();
            panelMainMenu->Location = Point(xMain, yMain);
            panelMainMenu->Size = Drawing::Size(260, 390);
            panelMainMenu->AutoScroll = true;
            this->Controls->Add(panelMainMenu);

            panelSubMenu = gcnew Panel();
            panelSubMenu->Location = Point(xSub, ySub);
            panelSubMenu->Size = Drawing::Size(260, 390);
            panelSubMenu->AutoScroll = true;
            panelSubMenu->HorizontalScroll->Enabled = false;
            panelSubMenu->HorizontalScroll->Visible = false;
            this->Controls->Add(panelSubMenu);

            int y = 10;

            if (role == ROLE_DANCER) {
                Button^ btnCalendar = createButton(L"My Calendar", 10, y, mainBtnSize);
                btnCalendar->Click += gcnew EventHandler(this, &MainForm::btnMyCalendar_Click);
                panelMainMenu->Controls->Add(btnCalendar);
                y += gap; 
                
                Button^ btnEventsMenu = createButton(L"Events >", 10, y, mainBtnSize);
                btnEventsMenu->Click += gcnew EventHandler(this, &MainForm::showEventsSubMenu);
                panelMainMenu->Controls->Add(btnEventsMenu);
                y += gap;

                Button^ btnGroupsMenu = createButton(L"Groups >", 10, y, mainBtnSize);
                btnGroupsMenu->Click += gcnew EventHandler(this, &MainForm::showGroupsSubMenu);
                panelMainMenu->Controls->Add(btnGroupsMenu);
                y += gap;

                Button^ btnMembershipMenu = createButton(L"Memberships >", 10, y, mainBtnSize);
                btnMembershipMenu->Click += gcnew EventHandler(this, &MainForm::showMembershipsSubMenu);
                panelMainMenu->Controls->Add(btnMembershipMenu);
                y += gap;

                Button^ btnAbsencesMenu = createButton(L"Absences >", 10, y, mainBtnSize);
                btnAbsencesMenu->Click += gcnew EventHandler(this, &MainForm::showAbsencesSubMenu);
                panelMainMenu->Controls->Add(btnAbsencesMenu);
                y += gap;

                btnSchedule = createButton(L"Schedule", 10, y, mainBtnSize);
                btnSchedule->Click += gcnew EventHandler(this, &MainForm::btnSchedule_Click);
                panelMainMenu->Controls->Add(btnSchedule);
                y += gap;

                Button^ btnInfoMenu = createButton(L"Info >", 10, y, mainBtnSize);
                btnInfoMenu->Click += gcnew EventHandler(this, &MainForm::showInfoSubMenu);
                panelMainMenu->Controls->Add(btnInfoMenu);
                y += gap;
            }
            else if (role == ROLE_COACH) {
                Button^ btnSessionsMenu = createButton(L"Sessions >", 10, y, mainBtnSize);
                btnSessionsMenu->Click += gcnew EventHandler(this, &MainForm::showCoachSessionsSubMenu);
                panelMainMenu->Controls->Add(btnSessionsMenu);
                y += gap;

                Button^ btnGroupsMenu = createButton(L"Groups >", 10, y, mainBtnSize);
                btnGroupsMenu->Click += gcnew EventHandler(this, &MainForm::showGroupsSubMenu);
                panelMainMenu->Controls->Add(btnGroupsMenu);
                y += gap;

                Button^ btnAbsencesMenu = createButton(L"Absences >", 10, y, mainBtnSize);
                btnAbsencesMenu->Click += gcnew EventHandler(this, &MainForm::showAbsencesSubMenu);
                panelMainMenu->Controls->Add(btnAbsencesMenu);
                y += gap;

                Button^ btnInfoMenu = createButton(L"Info >", 10, y, mainBtnSize);
                btnInfoMenu->Click += gcnew EventHandler(this, &MainForm::showInfoSubMenu);
                panelMainMenu->Controls->Add(btnInfoMenu);
                y += gap;

                Button^ btnInstagram = createButton(L"My Instagram", 10, y, mainBtnSize);
                btnInstagram->Click += gcnew EventHandler(this, &MainForm::btnMyInstagram_Click);
                panelMainMenu->Controls->Add(btnInstagram);

                y += gap;

                Button^ btnEditInstagram = createButton(L"Edit My Instagram", 10, y, mainBtnSize);
                btnEditInstagram->Click += gcnew EventHandler(this, &MainForm::btnEditMyInstagram_Click);
                panelMainMenu->Controls->Add(btnEditInstagram);
            }
            else if (role == ROLE_ADMIN) {
                Button^ btnUsersMenu = createButton(L"Users >", 10, y, mainBtnSize);
                btnUsersMenu->Click += gcnew EventHandler(this, &MainForm::showUsersSubMenu);
                panelMainMenu->Controls->Add(btnUsersMenu);
                y += gap;

                Button^ btnGroupsMenu = createButton(L"Groups >", 10, y, mainBtnSize);
                btnGroupsMenu->Click += gcnew EventHandler(this, &MainForm::showGroupsSubMenu);
                panelMainMenu->Controls->Add(btnGroupsMenu);
                y += gap;

                Button^ btnJoinRequestsMenu = createButton(L"Join Requests >", 10, y, mainBtnSize);
                btnJoinRequestsMenu->Click += gcnew EventHandler(this, &MainForm::showJoinRequestsSubMenu);
                panelMainMenu->Controls->Add(btnJoinRequestsMenu);
                y += gap;

                Button^ btnSessionsEventsMenu = createButton(L"Sessions and Events >", 10, y, mainBtnSize);
                btnSessionsEventsMenu->Click += gcnew EventHandler(this, &MainForm::showSessionsEventsSubMenu);
                panelMainMenu->Controls->Add(btnSessionsEventsMenu);
                y += gap;

                Button^ btnMembershipsMenu = createButton(L"Memberships >", 10, y, mainBtnSize);
                btnMembershipsMenu->Click += gcnew EventHandler(this, &MainForm::showMembershipsSubMenu);
                panelMainMenu->Controls->Add(btnMembershipsMenu);
                y += gap;

                Button^ btnStudioInfoMenu = createButton(L"Studio Info >", 10, y, mainBtnSize);
                btnStudioInfoMenu->Click += gcnew EventHandler(this, &MainForm::showStudioInfoSubMenu);
                panelMainMenu->Controls->Add(btnStudioInfoMenu);
                y += gap;

                Button^ btnScheduleMenu = createButton(L"Schedule", 10, y, mainBtnSize);
                btnScheduleMenu->Click += gcnew EventHandler(this, &MainForm::btnSchedule_Click);
                panelMainMenu->Controls->Add(btnScheduleMenu);
                y += gap;

                Button^ btnCoachActionsMenu = createButton(L"Coach Actions >", 10, y, mainBtnSize);
                btnCoachActionsMenu->Click += gcnew EventHandler(this, &MainForm::showCoachActionsSubMenu);
                panelMainMenu->Controls->Add(btnCoachActionsMenu);
                y += gap;

                Button^ btnAnnouncementsMenu = createButton(L"Announcements >", 10, y, mainBtnSize);
                btnAnnouncementsMenu->Click += gcnew EventHandler(this, &MainForm::showAnnouncementsSubMenu);
                panelMainMenu->Controls->Add(btnAnnouncementsMenu);
            }

            btnLogout = createButton(L"Logout", xMain + 10, 535, mainBtnSize);
            btnLogout->Click += gcnew EventHandler(this, &MainForm::btnLogout_Click);
            this->Controls->Add(btnLogout);

            txtOutput = gcnew RichTextBox();
            txtOutput->ReadOnly = true;
            txtOutput->WordWrap = false;
            txtOutput->ScrollBars = RichTextBoxScrollBars::Both;
            txtOutput->Location = Point(650, 120);
            txtOutput->Size = Drawing::Size(560, 470);
            txtOutput->Font = gcnew Drawing::Font(L"Consolas", 10);
            txtOutput->BorderStyle = BorderStyle::None;
            this->Controls->Add(txtOutput);

            applyThemeToAll();
        }

        Button^ createButton(String^ text, int x, int y, Drawing::Size size)
        {
            Button^ btn = gcnew Button();
            btn->Text = text;
            btn->FlatStyle = FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 2;
            btn->FlatAppearance->BorderColor = darkTheme
                ? Color::FromArgb(220, 225, 235)
                : Color::FromArgb(180, 185, 195);
            btn->FlatAppearance->MouseDownBackColor = Color::FromArgb(120, 90, 255);
            btn->Width = size.Width;
            btn->Height = size.Height;
            btn->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            btn->Cursor = Cursors::Hand;
            btn->TextAlign = ContentAlignment::MiddleCenter;
            btn->UseVisualStyleBackColor = false;
            btn->MouseEnter += gcnew EventHandler(this, &MainForm::buttonHoverEnter);
            btn->MouseLeave += gcnew EventHandler(this, &MainForm::buttonHoverLeave);

            if (darkTheme) {
                btn->BackColor = Color::FromArgb(38, 48, 72);
                btn->ForeColor = Color::WhiteSmoke;
            }
            else {
                btn->BackColor = Color::White;
                btn->ForeColor = Color::FromArgb(50, 50, 50);
            }

            btn->Location = Point(x, y);
            btn->Size = size;

            return btn;
        }

        TextBox^ createTextBox(String^ text, int x, int y, Drawing::Size size)
        {
            TextBox^ tb = gcnew TextBox();
            tb->Text = text;
            tb->Location = Point(x, y);
            tb->Size = size;
            return tb;
        }

        void showError(String^ text)
        {
            txtOutput->ForeColor = Color::FromArgb(255, 120, 120);
            txtOutput->Text = text;
        }

        void showSuccess(String^ text)
        {
            txtOutput->ForeColor = darkTheme
                ? Color::FromArgb(130, 255, 180)
                : Color::FromArgb(20, 130, 70);

            txtOutput->Text = text;
        }

        void showNormal(std::string text)
        {
            if (txtOutput != nullptr) {
                txtOutput->ForeColor = darkTheme
                    ? Color::WhiteSmoke
                    : Color::FromArgb(45, 45, 45);

                txtOutput->BackColor = darkTheme
                    ? Color::FromArgb(15, 19, 30)
                    : Color::White;
            }

            String^ managedText = gcnew String(text.c_str());
            managedText = managedText->Replace("\n", Environment::NewLine);

            txtOutput->Text = managedText;
        }

        void showScrollableWindow(String^ title, std::string text)
        {
            Form^ f = gcnew Form();
            f->Text = title;
            f->Size = Drawing::Size(520, 620);
            f->StartPosition = FormStartPosition::CenterParent;

            RichTextBox^ box = gcnew RichTextBox();
            box->ReadOnly = true;
            box->WordWrap = true;
            box->ScrollBars = RichTextBoxScrollBars::Vertical;
            box->Dock = DockStyle::Fill;
            box->Font = gcnew Drawing::Font(L"Consolas", 10);

            String^ managedText = gcnew String(text.c_str());
            managedText = managedText->Replace("\n", Environment::NewLine);
            box->Text = managedText;

            f->Controls->Add(box);
            f->ShowDialog();
        }

        bool isDarkTheme()
        {
            return darkTheme;
        }

        void btnLogin_Click(Object^ sender, EventArgs^ e)
        {
            std::string phone = marshal_as<std::string>(txtPhone->Text);
            std::string password = marshal_as<std::string>(txtPassword->Text);

            int userIndex = app->loginWithPhonePassword(phone, password);

            if (userIndex == -2) {
                lblMessage->Text = L"Registration is waiting for admin approval.";
                return;
            }

            if (userIndex == -3) {
                lblMessage->Text = L"Registration was rejected.";
                return;
            }

            if (userIndex == -1) {
                lblMessage->Text = L"Invalid phone or password.";
                return;
            }

            showMainMenu(userIndex);
        }

        void btnLogout_Click(Object^ sender, EventArgs^ e)
        {
            currentUserIndex = -1;
            InitializeComponent();
        }

        void btnMyGroups_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getGroupsTextForUser(currentUserIndex));
        }

        void btnSchedule_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getWeeklyScheduleText());
        }

        void btnMemberships_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getMembershipsTextForUser(currentUserIndex));
        }

        void btnStudioInfo_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getStudioInfoText());
        }

        void btnEvents_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getEventsTextForUser(currentUserIndex, true));
        }

        void btnAllEvents_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getEventsTextForUser(currentUserIndex, false));
        }

        void btnSummary_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getSummaryText());
        }

        void btnSortUsers_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->sortUsersByNameText());
        }

        void btnSortEvents_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->sortEventsByDateText());
        }

        void btnSortEventsByTitle_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->sortEventsByTitleText());
        }

        void btnFilterDancers_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->filterUsersByRoleText(ROLE_DANCER));
        }

        void btnFilterCompetitions_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->filterEventsByTypeText(EVENT_COMPETITION));
        }

        void btnFilterMyGroupsByCoach_Click(Object^ sender, EventArgs^ e)
        {
            int coachId = app->getCurrentUserId(currentUserIndex);
            showNormal(app->filterGroupsByCoachText(coachId));
        }

        void btnActiveMemberships_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->filterActiveMembershipsText());
        }

        void btnDeleteEvent_Click(Object^ sender, EventArgs^ e)
        {
            if (app->getUserRoleByIndex(currentUserIndex) != ROLE_ADMIN) {
                showError(L"Access denied.");
                return;
            }

            String^ input = Interaction::InputBox(
                L"Enter event ID:",
                L"Delete Event",
                L"",
                -1,
                -1
            );

            int eventId;

            if (!Int32::TryParse(input, eventId)) {
                showError(L"Invalid event ID.");
                return;
            }

            if (MessageBox::Show(
                L"Are you sure you want to delete this event?",
                L"Confirm delete",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Warning
            ) == System::Windows::Forms::DialogResult::No) {
                return;
            }

            bool deleted = app->deleteEventById(eventId);

            if (deleted) {
                showNormal(app->getEventsTextForUser(currentUserIndex, false));
            }
            else {
                showError(L"Event not found.");
            }
        }

        void btnAddEvent_Click(Object^ sender, EventArgs^ e)
        {
            if (app->getUserRoleByIndex(currentUserIndex) != ROLE_ADMIN) {
                showError(L"Access denied.");
                return;
            }

            String^ typeInput = Interaction::InputBox(
                L"Event type:\n1 - Competition\n2 - Concert\n3 - General",
                L"Add Event",
                L"3",
                -1,
                -1
            );

            int type;
            if (!Int32::TryParse(typeInput, type) ||
                type < EVENT_COMPETITION ||
                type > EVENT_GENERAL)
            {
                showError(L"Invalid event type.");
                return;
            }

            String^ titleInput = Interaction::InputBox(
                L"Event title:",
                L"Add Event",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(titleInput)) {
                showError(L"Event title is required.");
                return;
            }

            String^ dateInput = Interaction::InputBox(
                L"Date YYYYMMDD:",
                L"Add Event",
                L"",
                -1,
                -1
            );

            int date;
            if (!Int32::TryParse(dateInput, date) || dateInput->Length != 8) {
                showError(L"Invalid date.");
                return;
            }

            String^ timeInput = Interaction::InputBox(
                L"Time HHMM:",
                L"Add Event",
                L"1800",
                -1,
                -1
            );

            int time;
            if (!Int32::TryParse(timeInput, time)) {
                showError(L"Invalid time.");
                return;
            }

            String^ noteInput = Interaction::InputBox(
                L"Note:",
                L"Add Event",
                L"",
                -1,
                -1
            );

            bool ok = app->addEventFromUi(
                marshal_as<std::string>(titleInput),
                date,
                time,
                type,
                marshal_as<std::string>(noteInput)
            );

            if (ok)
                showNormal(app->getEventsTextForUser(currentUserIndex, false));
            else
                showError(L"Could not add event.");
        }

        void btnSearchEvent_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter event title keyword:",
                L"Search Event",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(input)) {
                showError(L"Search cancelled or empty keyword.");
                return;
            }

            std::string keyword = marshal_as<std::string>(input);
            showNormal(app->searchEventsByTitleText(keyword));
        }

        void btnSearchUser_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter user name keyword:",
                L"Search User",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(input)) {
                showError(L"Search cancelled or empty keyword.");
                return;
            }

            std::string keyword = marshal_as<std::string>(input);
            showNormal(app->searchUsersByNameText(keyword));
        }

        void btnSearchGroup_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter group name keyword:",
                L"Search Group",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(input)) {
                showError(L"Search cancelled or empty keyword.");
                return;
            }

            std::string keyword = marshal_as<std::string>(input);
            showNormal(app->searchGroupsByNameText(keyword));
        }

        void clearPlaceholder(Object^ sender, EventArgs^ e)
        {
            TextBox^ tb = dynamic_cast<TextBox^>(sender);
            if (tb != nullptr) {
                tb->Text = L"";
            }
        }

        void restorePlaceholder(Object^ sender, EventArgs^ e)
        {
            TextBox^ tb = dynamic_cast<TextBox^>(sender);

            if (tb == nullptr || tb->Text != L"") {
                return;
            }

            if (tb == txtDeleteEventId) {
                tb->Text = L"Event ID";
            }
            else if (tb == txtEventName) {
                tb->Text = L"Event Name";
            }
            else if (tb == txtEventDate) {
                tb->Text = L"YYYYMMDD";
            }
        }

        void themeChanged(Object^ sender, EventArgs^ e)
        {
            if (loadingTheme) return;

            darkTheme = cmbTheme->SelectedItem->ToString() == L"Dark";
            applyThemeToAll();
        }

        void applyLightTheme()
        {
            this->BackColor = Color::FromArgb(238, 242, 247);

            if (panelMainMenu != nullptr)
                panelMainMenu->BackColor = Color::FromArgb(245, 247, 250);

            if (panelSubMenu != nullptr)
                panelSubMenu->BackColor = Color::FromArgb(245, 247, 250);

            if (txtOutput != nullptr)
            {
                txtOutput->BackColor = Color::White;
                txtOutput->ForeColor = Color::FromArgb(35, 45, 60);
                txtOutput->Font = gcnew Drawing::Font(L"Cascadia Mono", 10);
                txtOutput->BorderStyle = BorderStyle::FixedSingle;
            }
        }

        void applyDarkTheme()
        {
            this->BackColor = Color::FromArgb(17, 22, 34);

            if (panelMainMenu != nullptr)
                panelMainMenu->BackColor = Color::FromArgb(22, 28, 43);

            if (panelSubMenu != nullptr)
                panelSubMenu->BackColor = Color::FromArgb(28, 35, 52);

            if (txtOutput != nullptr)
            {
                txtOutput->BackColor = Color::FromArgb(15, 19, 30);
                txtOutput->ForeColor = Color::WhiteSmoke;

                txtOutput->Font =
                    gcnew Drawing::Font(L"Cascadia Mono", 10);

                txtOutput->BorderStyle =
                    BorderStyle::None;
            }
        }

        void applyThemeToAll()
        {
            if (darkTheme)
                applyDarkTheme();
            else
                applyLightTheme();

            for each (Control ^ c in this->Controls) {
                applyTheme(c);
            }
        }

        void applyTheme(Control^ c)
        {
            Color formBack = darkTheme
                ? Color::FromArgb(17, 22, 34)
                : Color::FromArgb(238, 242, 247);

            Color panelBack = darkTheme
                ? Color::FromArgb(22, 28, 43)
                : Color::FromArgb(245, 247, 250);

            Color subPanelBack = darkTheme
                ? Color::FromArgb(28, 35, 52)
                : Color::FromArgb(245, 247, 250);

            Color buttonBack = darkTheme
                ? Color::FromArgb(38, 48, 72)
                : Color::White;

            Color inputBack = darkTheme
                ? Color::FromArgb(15, 19, 30)
                : Color::White;

            Color textColor = darkTheme
                ? Color::WhiteSmoke
                : Color::FromArgb(45, 45, 45);

            if (c == panelMainMenu) {
                c->BackColor = panelBack;
            }
            else if (c == panelSubMenu) {
                c->BackColor = subPanelBack;
            }
            else if (dynamic_cast<Button^>(c) != nullptr)
            {
                Button^ b = safe_cast<Button^>(c);

                b->FlatStyle = FlatStyle::Flat;
                b->FlatAppearance->BorderSize = 2;

                b->BackColor = darkTheme
                    ? Color::FromArgb(38, 48, 72)
                    : Color::White;

                b->ForeColor = darkTheme
                    ? Color::White
                    : Color::FromArgb(35, 45, 60);

                b->FlatAppearance->BorderColor = darkTheme
                    ? Color::FromArgb(220, 225, 235)
                    : Color::FromArgb(180, 185, 195);

                b->Font = gcnew Drawing::Font(L"Segoe UI", 10);
                b->UseVisualStyleBackColor = false;
                b->Cursor = Cursors::Hand;
            }
            else if (dynamic_cast<TextBox^>(c) != nullptr ||
                dynamic_cast<ComboBox^>(c) != nullptr ||
                dynamic_cast<CheckedListBox^>(c) != nullptr)
            {
                c->BackColor = inputBack;
                c->ForeColor = textColor;
                c->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            }
            else if (dynamic_cast<RichTextBox^>(c) != nullptr) {
                c->BackColor = inputBack;
                c->ForeColor = textColor;
                c->Font = gcnew Drawing::Font(L"Cascadia Mono", 10);
            }
            else {
                c->BackColor = formBack;
                c->ForeColor = textColor;
            }

            for each (Control ^ child in c->Controls) {
                applyTheme(child);
            }
        }

        void showEventsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"EVENTS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 40;
            int gap = 40;
            System::Drawing::Size size = Drawing::Size(230, 32);

            Button^ b1 = createButton(L"My Events", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnEvents_Click);
            panelSubMenu->Controls->Add(b1);
            y += gap;

            Button^ bHistory = createButton(L"Event History", 10, y, size);
            bHistory->Click += gcnew EventHandler(this, &MainForm::btnEventHistory_Click);
            panelSubMenu->Controls->Add(bHistory);
            y += gap;

            Button^ b2 = createButton(L"All Events", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnAllEvents_Click);
            panelSubMenu->Controls->Add(b2);
            y += gap;

            Button^ b3 = createButton(L"Search Event", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnSearchEvent_Click);
            panelSubMenu->Controls->Add(b3);
            y += gap;

            Button^ b4 = createButton(L"Sort by Date", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnSortEvents_Click);
            panelSubMenu->Controls->Add(b4);
            y += gap;

            Button^ b5 = createButton(L"Sort by Title", 10, y, size);
            b5->Click += gcnew EventHandler(this, &MainForm::btnSortEventsByTitle_Click);
            panelSubMenu->Controls->Add(b5);
            y += gap;

            Button^ b6 = createButton(L"Filter Competitions", 10, y, size);
            b6->Click += gcnew EventHandler(this, &MainForm::btnFilterCompetitions_Click);
            panelSubMenu->Controls->Add(b6);
            y += gap;

            if (app->getUserRoleByIndex(currentUserIndex) == ROLE_ADMIN) {
                txtDeleteEventId = createTextBox(L"Event ID", 10, y, size);
                txtDeleteEventId->Click += gcnew EventHandler(this, &MainForm::clearPlaceholder);
                txtDeleteEventId->Leave += gcnew EventHandler(this, &MainForm::restorePlaceholder);
                panelSubMenu->Controls->Add(txtDeleteEventId);
                y += gap;

                Button^ del = createButton(L"Delete Event", 10, y, size);
                del->Click += gcnew EventHandler(this, &MainForm::btnDeleteEvent_Click);
                panelSubMenu->Controls->Add(del);
                y += gap;

                txtEventName = createTextBox(L"Event Name", 10, y, size);
                txtEventName->Click += gcnew EventHandler(this, &MainForm::clearPlaceholder);
                txtEventName->Leave += gcnew EventHandler(this, &MainForm::restorePlaceholder);
                panelSubMenu->Controls->Add(txtEventName);
                y += gap;

                txtEventDate = createTextBox(L"YYYYMMDD", 10, y, size);
                txtEventDate->Click += gcnew EventHandler(this, &MainForm::clearPlaceholder);
                txtEventDate->Leave += gcnew EventHandler(this, &MainForm::restorePlaceholder);
                panelSubMenu->Controls->Add(txtEventDate);
                y += gap;

                Button^ add = createButton(L"Add Event", 10, y, size);
                add->Click += gcnew EventHandler(this, &MainForm::btnAddEvent_Click);
                panelSubMenu->Controls->Add(add);
                y += gap;

                Button^ bAddUser = createButton(L"Add User To Event", 10, y, size);
                bAddUser->Click += gcnew EventHandler(this, &MainForm::btnAddUserToEvent_Click);
                panelSubMenu->Controls->Add(bAddUser);
                y += gap;

                Button^ bAddGroup = createButton(L"Add Group To Event", 10, y, size);
                bAddGroup->Click += gcnew EventHandler(this, &MainForm::btnAddGroupToEvent_Click);
                panelSubMenu->Controls->Add(bAddGroup);
                y += gap;

                Button^ bAddAll = createButton(L"Add All Dancers", 10, y, size);
                bAddAll->Click += gcnew EventHandler(this, &MainForm::btnAddAllDancersToEvent_Click);
                panelSubMenu->Controls->Add(bAddAll);
                y += gap;

                Button^ bRemove = createButton(L"Remove User From Event", 10, y, size);
                bRemove->Click += gcnew EventHandler(this, &MainForm::btnRemoveUserFromEvent_Click);
                panelSubMenu->Controls->Add(bRemove);
                y += gap;

                Button^ bParticipants = createButton(L"Event Participants", 10, y, size);
                bParticipants->Click += gcnew EventHandler(this, &MainForm::btnShowEventParticipants_Click);
                panelSubMenu->Controls->Add(bParticipants);
            }

            applyThemeToAll();
        }

        void showUsersSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"USERS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ b1 = createButton(L"Show All Users", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnSortUsers_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ b2 = createButton(L"Search User", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnSearchUser_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            Button^ b3 = createButton(L"Show Dancers", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnFilterDancers_Click);
            panelSubMenu->Controls->Add(b3);
            y += 45;

            Button^ b4 = createButton(L"Show Coaches", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnFilterCoaches_Click);
            panelSubMenu->Controls->Add(b4);
            y += 45;

            Button^ b5 = createButton(L"Add Coach", 10, y, size);
            b5->Click += gcnew EventHandler(this, &MainForm::btnAddCoach_Click);
            panelSubMenu->Controls->Add(b5);
            y += 45;

            Button^ b6 = createButton(L"Delete User", 10, y, size);
            b6->Click += gcnew EventHandler(this, &MainForm::btnDeleteUser_Click);
            panelSubMenu->Controls->Add(b6);
            y += 45;

            Button^ b7 = createButton(L"Remove Dancer From Group", 10, y, size);
            b7->Click += gcnew EventHandler(this, &MainForm::btnRemoveDancerFromGroup_Click);
            panelSubMenu->Controls->Add(b7);

            applyThemeToAll();
        }

        void showGroupsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"GROUPS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);
            int role = app->getUserRoleByIndex(currentUserIndex);

            if (role == ROLE_DANCER) {
                Button^ b1 = createButton(L"My Groups", 10, y, size);
                b1->Click += gcnew EventHandler(this, &MainForm::btnMyGroups_Click);
                panelSubMenu->Controls->Add(b1);
                y += 45;

                Button^ b4 = createButton(L"Available Groups", 10, y, size);
                b4->Click += gcnew EventHandler(this, &MainForm::btnAvailableGroups_Click);
                panelSubMenu->Controls->Add(b4);
                y += 45;

                Button^ b5 = createButton(L"Join Group Request", 10, y, size);
                b5->Click += gcnew EventHandler(this, &MainForm::btnJoinGroupRequest_Click);
                panelSubMenu->Controls->Add(b5);
            }

            Button^ b2 = createButton(L"Search Group", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnSearchGroup_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            if (role == ROLE_ADMIN) {

                Button^ b5 = createButton(L"All Groups", 10, y, size);
                b5->Click += gcnew EventHandler(this, &MainForm::btnAllGroups_Click);
                panelSubMenu->Controls->Add(b5);
                y += 45;

                Button^ bPendingJoin = createButton(L"Pending Join Requests", 10, y, size);
                bPendingJoin->Click += gcnew EventHandler(this, &MainForm::btnPendingJoinRequests_Click);
                panelSubMenu->Controls->Add(bPendingJoin);
                y += 45;

                Button^ bApproveJoin = createButton(L"Approve Join Request", 10, y, size);
                bApproveJoin->Click += gcnew EventHandler(this, &MainForm::btnApproveJoinRequest_Click);
                panelSubMenu->Controls->Add(bApproveJoin);
                y += 45;

                Button^ bRejectJoin = createButton(L"Reject Join Request", 10, y, size);
                bRejectJoin->Click += gcnew EventHandler(this, &MainForm::btnRejectJoinRequest_Click);
                panelSubMenu->Controls->Add(bRejectJoin);
                y += 45;

                Button^ bAdd = createButton(L"Add Group", 10, y, size);
                bAdd->Click += gcnew EventHandler(this, &MainForm::btnCreateGroup_Click);
                panelSubMenu->Controls->Add(bAdd);
                y += 45;

                Button^ bAssign = createButton(L"Assign Dancer To Group", 10, y, size);
                bAssign->Click += gcnew EventHandler(this, &MainForm::btnAddUserToGroup_Click);
                panelSubMenu->Controls->Add(bAssign);
                y += 45;

                Button^ b6 = createButton(L"Edit Group Name", 10, y, size);
                b6->Click += gcnew EventHandler(this, &MainForm::btnRenameGroup_Click);
                panelSubMenu->Controls->Add(b6);
                y += 45;

                Button^ bClose = createButton(L"Close Group", 10, y, size);
                bClose->Click += gcnew EventHandler(this, &MainForm::btnCloseGroup_Click);
                panelSubMenu->Controls->Add(bClose);
                y += 45;

                Button^ bOpen = createButton(L"Open Group", 10, y, size);
                bOpen->Click += gcnew EventHandler(this, &MainForm::btnOpenGroup_Click);
                panelSubMenu->Controls->Add(bOpen);
                y += 45;

                Button^ bDesc = createButton(L"Edit Group Description", 10, y, size);
                bDesc->Click += gcnew EventHandler(this, &MainForm::btnEditGroupDescription_Click);
                panelSubMenu->Controls->Add(bDesc);
                y += 45;

                Button^ bRules = createButton(L"Edit Group Rules", 10, y, size);
                bRules->Click += gcnew EventHandler(this, &MainForm::btnEditGroupRules_Click);
                panelSubMenu->Controls->Add(bRules);
            }

            if (role == ROLE_COACH || role == ROLE_ADMIN) {
                Button^ b3 = createButton(L"Filter Coach Groups", 10, y, size);
                b3->Click += gcnew EventHandler(this, &MainForm::btnFilterMyGroupsByCoach_Click);
                panelSubMenu->Controls->Add(b3);
                y += 45;

                Button^ b4 = createButton(L"Group Dancers", 10, y, size);
                b4->Click += gcnew EventHandler(this, &MainForm::btnGroupDancers_Click);
                panelSubMenu->Controls->Add(b4);
            }

            applyThemeToAll();
        }

        void showMembershipsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"MEMBERSHIPS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);
            int role = app->getUserRoleByIndex(currentUserIndex);

            if (role == ROLE_DANCER) {
                Button^ b1 = createButton(L"My Membership Status", 10, y, size);
                b1->Click += gcnew EventHandler(this, &MainForm::btnMembershipHistory_Click);
                panelSubMenu->Controls->Add(b1);
                y += 45;

                Button^ bTypes = createButton(L"Membership Types", 10, y, size);
                bTypes->Click += gcnew EventHandler(this, &MainForm::btnMembershipTypes_Click);
                panelSubMenu->Controls->Add(bTypes);
                y += 45;

                Button^ b2 = createButton(L"Buy Membership", 10, y, size);
                b2->Click += gcnew EventHandler(this, &MainForm::btnBuyMembership_Click);
                panelSubMenu->Controls->Add(b2);
                y += 45;
            }

            if (role == ROLE_ADMIN) {
                Button^ b1 = createButton(L"Show All Memberships", 10, y, size);
                b1->Click += gcnew EventHandler(this, &MainForm::btnAllMemberships_Click);
                panelSubMenu->Controls->Add(b1);
                y += 45;

                Button^ b2 = createButton(L"Activate Membership", 10, y, size);
                b2->Click += gcnew EventHandler(this, &MainForm::btnActivateMembership_Click);
                panelSubMenu->Controls->Add(b2);
                y += 45;

                Button^ bAttendance = createButton(L"Mark Attendance", 10, y, size);
                bAttendance->Click += gcnew EventHandler(this, &MainForm::btnMarkAttendanceUi_Click);
                panelSubMenu->Controls->Add(bAttendance);
                y += 45;
            }

            applyThemeToAll();
        }

        void showScheduleSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"SCHEDULE";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);
            int role = app->getUserRoleByIndex(currentUserIndex);

            Button^ bMonth = createButton(L"My Month Calendar", 10, y, size);
            bMonth->Click += gcnew EventHandler(this, &MainForm::btnMyCalendar_Click);
            panelSubMenu->Controls->Add(bMonth);
            y += 45;

            Button^ bWeekly = createButton(L"Weekly Schedule", 10, y, size);
            bWeekly->Click += gcnew EventHandler(this, &MainForm::btnSchedule_Click);
            panelSubMenu->Controls->Add(bWeekly);
            y += 45;

            if (role == ROLE_COACH || role == ROLE_ADMIN) {
                Button^ bSessions = createButton(L"My Sessions", 10, y, size);
                bSessions->Click += gcnew EventHandler(this, &MainForm::btnCoachSessions_Click);
                panelSubMenu->Controls->Add(bSessions);
                y += 45;
            }

            if (role == ROLE_ADMIN) {
                Button^ bAllSessions = createButton(L"All Sessions", 10, y, size);
                bAllSessions->Click += gcnew EventHandler(this, &MainForm::btnAllSessions_Click);
                panelSubMenu->Controls->Add(bAllSessions);
                y += 45;
            }

            applyThemeToAll();
        }

        void showAbsencesSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"ABSENCES";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);
            int role = app->getUserRoleByIndex(currentUserIndex);

            if (role == ROLE_DANCER) {
                Button^ b0 = createButton(L"My Sessions", 10, y, size);
                b0->Click += gcnew EventHandler(this, &MainForm::btnShowMySessions_Click);
                panelSubMenu->Controls->Add(b0);
                y += 45;

                Button^ b1 = createButton(L"Submit Absence", 10, y, size);
                b1->Click += gcnew EventHandler(this, &MainForm::btnSubmitAbsence_Click);
                panelSubMenu->Controls->Add(b1);
            }
            else if (role == ROLE_COACH || role == ROLE_ADMIN) {
                Button^ b1 = createButton(L"Coach Absences", 10, y, size);
                b1->Click += gcnew EventHandler(this, &MainForm::btnCoachAbsences_Click);
                panelSubMenu->Controls->Add(b1);
            }

            applyThemeToAll();
        }

        void showAdminToolsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"ADMIN TOOLS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ bDash = createButton(L"Dashboard Stats", 10, y, size);
            bDash->Click += gcnew EventHandler(this, &MainForm::btnDashboardStats_Click);
            panelSubMenu->Controls->Add(bDash);
            y += 45; 
            
            Button^ b1 = createButton(L"Summary", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnSummary_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ b2 = createButton(L"All Users", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnSortUsers_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            Button^ b3 = createButton(L"Active Memberships", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnActiveMemberships_Click);
            panelSubMenu->Controls->Add(b3);
            y += 45;

            Button^ b4 = createButton(L"Pending Registration Requests", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnPendingRegistrationRequests_Click);
            panelSubMenu->Controls->Add(b4);
            y += 45;

            Button^ bRegApprove = createButton(L"Approve Registration", 10, y, size);
            bRegApprove->Click += gcnew EventHandler(this, &MainForm::btnApproveRegistrationRequest_Click);
            panelSubMenu->Controls->Add(bRegApprove);
            y += 45;

            Button^ bRegReject = createButton(L"Reject Registration", 10, y, size);
            bRegReject->Click += gcnew EventHandler(this, &MainForm::btnRejectRegistrationRequest_Click);
            panelSubMenu->Controls->Add(bRegReject);
            y += 45;

            Button^ b7 = createButton(L"Add Session", 10, y, size);
            b7->Click += gcnew EventHandler(this, &MainForm::btnAddSession_Click);
            panelSubMenu->Controls->Add(b7);
            y += 45;

            Button^ b8 = createButton(L"Cancel Session", 10, y, size);
            b8->Click += gcnew EventHandler(this, &MainForm::btnCancelSession_Click);
            panelSubMenu->Controls->Add(b8);

            applyThemeToAll();
        }

        void showJoinRequestsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ b1 = createButton(L"Pending Registration Requests", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnPendingRegistrationRequests_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ bRegApprove = createButton(L"Approve Registration", 10, y, size);
            bRegApprove->Click += gcnew EventHandler(this, &MainForm::btnApproveRegistrationRequest_Click);
            panelSubMenu->Controls->Add(bRegApprove);
            y += 45;

            Button^ bRegReject = createButton(L"Reject Registration", 10, y, size);
            bRegReject->Click += gcnew EventHandler(this, &MainForm::btnRejectRegistrationRequest_Click);
            panelSubMenu->Controls->Add(bRegReject);
            y += 45;

            Button^ bWait = createButton(L"Show Waitlist Requests", 10, y, size);
            bWait->Click += gcnew EventHandler(this, &MainForm::btnShowWaitlistRequests_Click);
            panelSubMenu->Controls->Add(bWait);
            y += 45;

            Button^ bApproveWait = createButton(L"Approve Waitlist Request", 10, y, size);
            bApproveWait->Click += gcnew EventHandler(this, &MainForm::btnApproveWaitlistRequest_Click);
            panelSubMenu->Controls->Add(bApproveWait);
            

            applyThemeToAll();
        }

        void showSessionsEventsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"SESSIONS AND EVENTS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ b1 = createButton(L"Add Session", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnAddSession_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ b2 = createButton(L"Show All Sessions", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnAllSessions_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            Button^ b3 = createButton(L"All Events", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnAllEvents_Click);
            panelSubMenu->Controls->Add(b3);
            y += 45;

            Button^ b4 = createButton(L"Add Event", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnAddEvent_Click);
            panelSubMenu->Controls->Add(b4);
            y += 45;

            Button^ b5 = createButton(L"Delete Event", 10, y, size);
            b5->Click += gcnew EventHandler(this, &MainForm::btnDeleteEvent_Click);
            panelSubMenu->Controls->Add(b5);
            y += 45;

            Button^ b6 = createButton(L"Add User To Event", 10, y, size);
            b6->Click += gcnew EventHandler(this, &MainForm::btnAddUserToEvent_Click);
            panelSubMenu->Controls->Add(b6);
            y += 45;

            Button^ b7 = createButton(L"Add Group To Event", 10, y, size);
            b7->Click += gcnew EventHandler(this, &MainForm::btnAddGroupToEvent_Click);
            panelSubMenu->Controls->Add(b7);
            y += 45;

            Button^ b8 = createButton(L"Add All Dancers", 10, y, size);
            b8->Click += gcnew EventHandler(this, &MainForm::btnAddAllDancersToEvent_Click);
            panelSubMenu->Controls->Add(b8);
            y += 45;

            Button^ b9 = createButton(L"Remove User From Event", 10, y, size);
            b9->Click += gcnew EventHandler(this, &MainForm::btnRemoveUserFromEvent_Click);
            panelSubMenu->Controls->Add(b9);
            y += 45;

            Button^ b10 = createButton(L"Event Participants", 10, y, size);
            b10->Click += gcnew EventHandler(this, &MainForm::btnShowEventParticipants_Click);
            panelSubMenu->Controls->Add(b10);

            applyThemeToAll();
        }

        void showCoachSessionsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"COACH SESSIONS";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ b1 = createButton(L"My Sessions", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnCoachSessions_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ b2 = createButton(L"Cancel Session", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnCancelSession_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            Button^ b3 = createButton(L"Reschedule Session", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnRescheduleSession_Click);
            panelSubMenu->Controls->Add(b3);
            y += 45;

            Button^ b4 = createButton(L"Edit Session Note", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnEditSessionNote_Click);
            panelSubMenu->Controls->Add(b4);
            y += 45;

            Button^ bAttendance = createButton(L"Mark Attendance", 10, y, size);
            bAttendance->Click += gcnew EventHandler(this, &MainForm::btnMarkAttendanceUi_Click);
            panelSubMenu->Controls->Add(bAttendance);

            applyThemeToAll();
        }

        void showStudioInfoSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);
            int role = app->getUserRoleByIndex(currentUserIndex);

            Button^ b1 = createButton(L"Show Studio Info", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnStudioInfo_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            if (role == ROLE_ADMIN) {
                Button^ bStyles = createButton(L"Styles Info", 10, y, size);
                bStyles->Click += gcnew EventHandler(this, &MainForm::btnStylesInfo_Click);
                panelSubMenu->Controls->Add(bStyles);
                y += 45; 
                
                Button^ b2 = createButton(L"Edit Description", 10, y, size);
                b2->Click += gcnew EventHandler(this, &MainForm::btnEditStudioDescription_Click);
                panelSubMenu->Controls->Add(b2);
                y += 45;

                Button^ bEditStyle = createButton(L"Edit Style Info", 10, y, size);
                bEditStyle->Click += gcnew EventHandler(this, &MainForm::btnEditStyleInfo_Click);
                panelSubMenu->Controls->Add(bEditStyle);
                y += 45;

                Button^ b3 = createButton(L"Edit Rules", 10, y, size);
                b3->Click += gcnew EventHandler(this, &MainForm::btnEditStudioRules_Click);
                panelSubMenu->Controls->Add(b3);
                y += 45;

                Button^ b4 = createButton(L"Edit Instagram", 10, y, size);
                b4->Click += gcnew EventHandler(this, &MainForm::btnEditStudioInstagram_Click);
                panelSubMenu->Controls->Add(b4);
                y += 45;

                Button^ b5 = createButton(L"Edit TikTok", 10, y, size);
                b5->Click += gcnew EventHandler(this, &MainForm::btnEditStudioTikTok_Click);
                panelSubMenu->Controls->Add(b5);
                y += 45;

                Button^ bPhoto = createButton(L"Add Competition Photo Link", 10, y, size);
                bPhoto->Click += gcnew EventHandler(this, &MainForm::btnAddCompetitionPhotoLink_Click);
                panelSubMenu->Controls->Add(bPhoto);
                y += 45;

                Button^ bDeletePhoto = createButton(L"Delete Competition Photo Link", 10, y, size);
                bDeletePhoto->Click += gcnew EventHandler(this, &MainForm::btnDeleteCompetitionPhotoLink_Click);
                panelSubMenu->Controls->Add(bDeletePhoto);
                y += 45;

                Button^ b6 = createButton(L"Add Extra Info Link", 10, y, size);
                b6->Click += gcnew EventHandler(this, &MainForm::btnAddStudioExtraInfoLink_Click);
                panelSubMenu->Controls->Add(b6);
                y += 45;

                Button^ bDeleteExtra = createButton(L"Delete Extra Info Link", 10, y, size);
                bDeleteExtra->Click += gcnew EventHandler(this, &MainForm::btnDeleteStudioExtraInfoLink_Click);
                panelSubMenu->Controls->Add(bDeleteExtra);
                y += 45;

                Button^ bSeason = createButton(L"Edit Season Dates", 10, y, size);
                bSeason->Click += gcnew EventHandler(this, &MainForm::btnEditSeasonDates_Click);
                panelSubMenu->Controls->Add(bSeason);
            }

            applyThemeToAll();
        }

        void showInfoSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            Label^ title = gcnew Label();
            title->Text = L"INFO";
            title->Location = Point(10, 10);
            title->AutoSize = true;
            title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            panelSubMenu->Controls->Add(title);

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ bStudio = createButton(L"Studio Info", 10, y, size);
            bStudio->Click += gcnew EventHandler(this, &MainForm::btnStudioInfo_Click);
            panelSubMenu->Controls->Add(bStudio);
            y += 45;

            Button^ bMedia = createButton(L"Studio Media", 10, y, size);
            bMedia->Click += gcnew EventHandler(this, &MainForm::btnStudioMedia_Click);
            panelSubMenu->Controls->Add(bMedia);
            y += 45;

            Button^ bStyles = createButton(L"Styles Info", 10, y, size);
            bStyles->Click += gcnew EventHandler(this, &MainForm::btnStylesInfo_Click);
            panelSubMenu->Controls->Add(bStyles);
            y += 45;

            Button^ bCoaches = createButton(L"Coaches Info", 10, y, size);
            bCoaches->Click += gcnew EventHandler(this, &MainForm::btnCoachesInfo_Click);
            panelSubMenu->Controls->Add(bCoaches);
            y += 45;

            Button^ bAnnouncements = createButton(L"Announcements", 10, y, size);
            bAnnouncements->Click += gcnew EventHandler(this, &MainForm::btnAnnouncements_Click);
            panelSubMenu->Controls->Add(bAnnouncements);

            applyThemeToAll();
        }

        void showCoachActionsSubMenu(Object^ sender, EventArgs^ e)
        {
            panelSubMenu->Controls->Clear();

            int y = 45;
            System::Drawing::Size size = Drawing::Size(220, 36);

            Button^ b1 = createButton(L"My Sessions", 10, y, size);
            b1->Click += gcnew EventHandler(this, &MainForm::btnCoachSessions_Click);
            panelSubMenu->Controls->Add(b1);
            y += 45;

            Button^ bMonth = createButton(L"My Month Calendar", 10, y, size);
            bMonth->Click += gcnew EventHandler(this, &MainForm::btnMyCalendar_Click);
            panelSubMenu->Controls->Add(bMonth);
            y += 45;

            Button^ b2 = createButton(L"View Absence Reasons", 10, y, size);
            b2->Click += gcnew EventHandler(this, &MainForm::btnCoachAbsences_Click);
            panelSubMenu->Controls->Add(b2);
            y += 45;

            Button^ b3 = createButton(L"Cancel Session", 10, y, size);
            b3->Click += gcnew EventHandler(this, &MainForm::btnCancelSession_Click);
            panelSubMenu->Controls->Add(b3);
            y += 45;

            Button^ b4 = createButton(L"Reschedule Session", 10, y, size);
            b4->Click += gcnew EventHandler(this, &MainForm::btnRescheduleSession_Click);
            panelSubMenu->Controls->Add(b4);
            y += 45;

            Button^ b5 = createButton(L"Edit Session Note", 10, y, size);
            b5->Click += gcnew EventHandler(this, &MainForm::btnEditSessionNote_Click);
            panelSubMenu->Controls->Add(b5);
            y += 45;

            Button^ bInsta = createButton(L"My Instagram", 10, y, size);
            bInsta->Click += gcnew EventHandler(this, &MainForm::btnMyInstagram_Click);
            panelSubMenu->Controls->Add(bInsta);
            y += 45;

            Button^ bEditInsta = createButton(L"Edit My Instagram", 10, y, size);
            bEditInsta->Click += gcnew EventHandler(this, &MainForm::btnEditMyInstagram_Click);
            panelSubMenu->Controls->Add(bEditInsta);

            applyThemeToAll();
        }

        void showRegisterScreen(Object^ sender, EventArgs^ e)
        {
            this->Controls->Clear();
            this->Size = Drawing::Size(700, 720);

            Label^ title = gcnew Label();
            title->Text = L"Dancer Registration";
            title->Font = gcnew Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            title->AutoSize = true;
            title->Location = Point(150, 35);
            this->Controls->Add(title);

            Label^ note = gcnew Label();
            note->Text = L"Your account will be pending until admin approval.";
            Label^ groupNote = gcnew Label();
            groupNote->Text = L"Choose dance styles/groups you want to join:";
            groupNote->AutoSize = true;
            groupNote->Location = Point(160, 275);
            this->Controls->Add(groupNote);;
            note->AutoSize = true;
            note->Location = Point(110, 75);
            this->Controls->Add(note);

            txtRegName = createTextBox(L"Full Name", 160, 115, Drawing::Size(240, 30));
            txtRegPhone = createTextBox(L"Phone", 160, 155, Drawing::Size(240, 30));
            txtRegAge = createTextBox(L"Age", 160, 195, Drawing::Size(240, 30));
            txtRegExperience = createTextBox(L"Experience", 160, 235, Drawing::Size(240, 30));

            clbRegGroups = gcnew CheckedListBox();
            clbRegGroups->Location = Point(160, 300);
            clbRegGroups->Size = Drawing::Size(360, 130);
            clbRegGroups->CheckOnClick = true;

            std::vector<std::string> groupNames = app->getAvailableGroupNamesForUi();

            for (const std::string& name : groupNames) {
                clbRegGroups->Items->Add(gcnew String(name.c_str()));
            }

            this->Controls->Add(clbRegGroups);

            txtRegPassword = createTextBox(
                L"Password",
                160,
                455,
                Drawing::Size(240, 30)
            );

            txtRegPassword->UseSystemPasswordChar = false;
            txtRegPassword->Click += gcnew EventHandler(
                this,
                &MainForm::clearRegisterPasswordPlaceholder
            );

            txtRegParentPhone = createTextBox(
                L"Parent Phone if under 18",
                160,
                500,
                Drawing::Size(240, 30)
            );

            btnRegister = gcnew Button();
            btnRegister->Text = L"Submit Registration";
            btnRegister->Location = Point(160, 555);
            btnRegister->Size = Drawing::Size(240, 38);
            btnRegister->Click += gcnew EventHandler(this, &MainForm::btnRegister_Click);

            btnBackToLogin = gcnew Button();
            btnBackToLogin->Text = L"Back";
            btnBackToLogin->Location = Point(160, 605);
            btnBackToLogin->Size = Drawing::Size(240, 38);
            btnBackToLogin->Click += gcnew EventHandler(this, &MainForm::backToLogin_Click);

            lblMessage = gcnew Label();
            lblMessage->Location = Point(80, 655);
            lblMessage->Size = Drawing::Size(420, 60);

            this->Controls->Add(txtRegName);
            this->Controls->Add(txtRegPhone);
            this->Controls->Add(txtRegAge);
            this->Controls->Add(txtRegExperience);
            this->Controls->Add(clbRegStyles);
            this->Controls->Add(txtRegPassword);
            this->Controls->Add(txtRegParentPhone);
            this->Controls->Add(btnRegister);
            this->Controls->Add(btnBackToLogin);
            this->Controls->Add(lblMessage);

            Button^ btnRegStudioInfo = gcnew Button();
            btnRegStudioInfo->Text = L"Studio Info";
            btnRegStudioInfo->Location = Point(420, 115);
            btnRegStudioInfo->Size = Drawing::Size(120, 30);
            btnRegStudioInfo->Click += gcnew EventHandler(this, &MainForm::btnGuestStudioInfo_Click);

            Button^ btnRegSchedule = gcnew Button();
            btnRegSchedule->Text = L"Schedule";
            btnRegSchedule->Location = Point(420, 155);
            btnRegSchedule->Size = Drawing::Size(120, 30);
            btnRegSchedule->Click += gcnew EventHandler(this, &MainForm::btnGuestSchedule_Click);

            Button^ btnRegGroups = gcnew Button();
            btnRegGroups->Text = L"Groups";
            btnRegGroups->Location = Point(420, 195);
            btnRegGroups->Size = Drawing::Size(120, 30);
            btnRegGroups->Click += gcnew EventHandler(this, &MainForm::btnGuestAvailableGroups_Click);

            this->Controls->Add(btnRegStudioInfo);
            this->Controls->Add(btnRegSchedule);
            this->Controls->Add(btnRegGroups);

            applyThemeToAll();
        }

        void backToLogin_Click(Object^ sender, EventArgs^ e)
        {
            InitializeComponent();
        }

        void btnRegister_Click(Object^ sender, EventArgs^ e)
        {
            if (txtRegName->Text == L"" || txtRegName->Text == L"Full Name" ||
                txtRegPhone->Text == L"" || txtRegPhone->Text == L"Phone" ||
                txtRegAge->Text == L"" || txtRegAge->Text == L"Age" ||
                txtRegExperience->Text == L"" || txtRegExperience->Text == L"Experience" ||
                txtRegPassword->Text == L"" || txtRegPassword->Text == L"Password")
            {
                lblMessage->ForeColor = Color::Red;
                lblMessage->Text = L"Please fill all required fields.";
                return;
            }

            int age;
            if (!Int32::TryParse(txtRegAge->Text, age) || age < 5 || age > 100) {
                lblMessage->ForeColor = Color::Red;
                lblMessage->Text = L"Invalid age.";
                return;
            }

            if (age < 18 &&
                (txtRegParentPhone->Text == L"" ||
                    txtRegParentPhone->Text == L"Parent Phone if under 18")) {
                lblMessage->ForeColor = Color::Red;
                lblMessage->Text = L"Parent phone is required for dancers under 18.";
                return;
            }

            if (clbRegGroups->CheckedItems->Count == 0) {
                lblMessage->ForeColor = Color::Red;
                lblMessage->Text = L"Please choose at least one group.";
                return;
            }

            std::string name = marshal_as<std::string>(txtRegName->Text);
            std::string phone = marshal_as<std::string>(txtRegPhone->Text);
            std::string password = marshal_as<std::string>(txtRegPassword->Text);
            std::string experience = marshal_as<std::string>(txtRegExperience->Text);

            String^ selectedGroups = L"";

            for each (Object ^ item in clbRegGroups->CheckedItems) {
                selectedGroups += item->ToString() + L"; ";
            }

            std::vector<int> groupIds;

            for each (Object ^ item in clbRegGroups->CheckedItems) {
                String^ groupName = item->ToString();
                std::string groupNameStd = marshal_as<std::string>(groupName);

                int groupId = app->findGroupIdByName(groupNameStd);

                if (groupId != -1) {
                    groupIds.push_back(groupId);
                }
            }

            std::string parentPhone = "";

            if (txtRegParentPhone->Text != L"" &&
                txtRegParentPhone->Text != L"Parent Phone if under 18") {
                parentPhone = marshal_as<std::string>(txtRegParentPhone->Text);
            }

            bool ok = app->registerDancerFromUi(
                name,
                phone,
                password,
                age,
                parentPhone,
                experience,
                groupIds
            );

            if (ok) {
                lblMessage->ForeColor = Color::DarkGreen;
                lblMessage->Text = L"Registration sent. Status: PENDING ADMIN APPROVAL.";
            }
            else {
                lblMessage->ForeColor = Color::Red;
                lblMessage->Text =
                    L"Registration failed. Phone may already exist or data is invalid.\n"
                    L"Password must contain at least 8 letters/digits.";
            }
        }

        void clearRegisterPasswordPlaceholder(Object^ sender, EventArgs^ e)
        {
            if (txtRegPassword->Text == L"Password") {
                txtRegPassword->Text = L"";
                txtRegPassword->UseSystemPasswordChar = true;
            }
        }

        void btnCoachAbsences_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getCoachAbsencesText(currentUserIndex));
        }

        void btnShowMySessions_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getSessionsTextForUser(currentUserIndex));
        }

        void btnSubmitAbsence_Click(Object^ sender, EventArgs^ e)
        {
            String^ sessionInput = Interaction::InputBox(
                L"Enter session ID:",
                L"Submit Absence",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(sessionInput)) {
                showError(L"Session ID is required.");
                return;
            }

            int sessionId;
            if (!Int32::TryParse(sessionInput, sessionId)) {
                showError(L"Invalid session ID.");
                return;
            }

            String^ reasonInput = Interaction::InputBox(
                L"Enter absence reason:",
                L"Submit Absence",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(reasonInput)) {
                showError(L"Reason is required.");
                return;
            }

            std::string reason = marshal_as<std::string>(reasonInput);

            bool ok = app->submitAbsenceFromUi(currentUserIndex, sessionId, reason);

            if (ok) {
                showSuccess(L"Absence submitted successfully.");
            }
            else {
                showError(L"Could not submit absence. Check session ID or duplicate absence.");
            }
        }
        
        void btnPendingUsers_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getPendingUsersText());
        }

        void btnApproveUser_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter user ID to approve:",
                L"Approve User",
                L"",
                -1,
                -1
            );

            int userId;
            if (!Int32::TryParse(input, userId)) {
                showError(L"Invalid user ID.");
                return;
            }

            if (app->approveUserFromUi(userId)) {
                showSuccess(L"User approved.");
            }
            else {
                showError(L"User not found.");
            }
        }

        void btnRejectUser_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter user ID to reject:",
                L"Reject User",
                L"",
                -1,
                -1
            );

            int userId;
            if (!Int32::TryParse(input, userId)) {
                showError(L"Invalid user ID.");
                return;
            }

            if (app->rejectUserFromUi(userId)) {
                showSuccess(L"User rejected.");
            }
            else {
                showError(L"User not found.");
            }
        }

        void btnAddSession_Click(Object^ sender, EventArgs^ e)
        {
            String^ groupInput = Interaction::InputBox(
                L"Group ID:",
                L"Add Session",
                L"",
                -1,
                -1
            );

            String^ dayInput = Interaction::InputBox(
                L"Day of week (1-7):",
                L"Add Session",
                L"",
                -1,
                -1
            );

            String^ timeInput = Interaction::InputBox(
                L"Time HHMM:",
                L"Add Session",
                L"",
                -1,
                -1
            );

            String^ durationInput = Interaction::InputBox(
                L"Duration minutes:",
                L"Add Session",
                L"60",
                -1,
                -1
            );

            String^ noteInput = Interaction::InputBox(
                L"Note:",
                L"Add Session",
                L"Regular class",
                -1,
                -1
            );

            int groupId;
            int day;
            int time;
            int duration;

            if (!Int32::TryParse(groupInput, groupId) ||
                !Int32::TryParse(dayInput, day) ||
                !Int32::TryParse(timeInput, time) ||
                !Int32::TryParse(durationInput, duration))
            {
                showError(L"Invalid input.");
                return;
            }

            if (app->addSessionFromUi(
                groupId,
                day,
                time,
                duration,
                marshal_as<std::string>(noteInput)
            ))
            {
                showSuccess(L"Session created.");
            }
            else
            {
                showError(L"Could not create session.");
            }
        }

        void btnCancelSession_Click(Object^ sender, EventArgs^ e)
        {
            String^ s = Interaction::InputBox(
                L"Session ID:",
                L"Cancel Session",
                L"",
                -1,
                -1
            );

            int sessionId;

            if (!Int32::TryParse(s, sessionId)) {
                showError(L"Invalid session ID.");
                return;
            }

            if (app->cancelSessionFromUi(sessionId))
                showSuccess(L"Session cancelled.");
            else
                showError(L"Session not found.");
        }

        void btnGuestStudioInfo_Click(Object^ sender, EventArgs^ e)
        {
            showScrollableWindow(L"Studio Info", app->getPublicStudioInfoText());
        }

        void btnGuestSchedule_Click(Object^ sender, EventArgs^ e)
        {
            showScrollableWindow(L"Weekly Schedule", app->getWeeklyScheduleText());
        }

        void btnGuestStyles_Click(Object^ sender, EventArgs^ e)
        {
            MessageBox::Show(
                L"Styles: Contemporary, Heels, Jazz Funk, Jazz Open, Lady Style, Show Group, Stretching.",
                L"Styles Info"
            );
        }

        void btnGuestAvailableGroups_Click(Object^ sender, EventArgs^ e)
        {
            showScrollableWindow(L"Available Groups", app->getAvailableGroupsForJoinText());
        }

        void btnAllSessions_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getAllSessionsText());
        }

        void btnMembershipStatus_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getMembershipStatusText(currentUserIndex));
        }

        void btnBuyMembership_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Enter number of classes, or 0 for unlimited:",
                L"Buy Membership",
                L"8",
                -1,
                -1
            );

            int classesTotal;

            if (!Int32::TryParse(input, classesTotal)) {
                showError(L"Invalid number.");
                return;
            }

            if (classesTotal < 0) {
                showError(L"Classes cannot be negative.");
                return;
            }

            bool ok = app->buyMembershipFromUi(currentUserIndex, classesTotal);

            if (ok)
                showNormal(
                    "Membership request submitted. Wait for admin activation.\n\n"
                    "Payment link:\n" +
                    std::string(app->getPaymentLinkText())
                );
            else
                showError(L"You already have active membership.");
        }

        void btnAddCoach_Click(Object^ sender, EventArgs^ e)
        {
            String^ name = Interaction::InputBox(L"Coach full name:", L"Add Coach", L"", -1, -1);
            String^ phone = Interaction::InputBox(L"Phone, exactly 8 digits:", L"Add Coach", L"", -1, -1);
            String^ password = Interaction::InputBox(L"Password, minimum 8 characters:", L"Add Coach", L"", -1, -1);

            if (String::IsNullOrWhiteSpace(name) ||
                String::IsNullOrWhiteSpace(phone) ||
                String::IsNullOrWhiteSpace(password))
            {
                showError(L"All fields are required.");
                return;
            }

            if (phone->Length != 8) {
                showError(L"Phone must be exactly 8 digits.");
                return;
            }

            if (password->Length < 8) {
                showError(L"Password must contain at least 8 letters/digits.");
                return;
            }

            bool ok = app->addCoachFromUi(
                marshal_as<std::string>(name),
                marshal_as<std::string>(phone),
                marshal_as<std::string>(password)
            );

            if (ok)
                showSuccess(L"Coach added successfully.");
            else
                showError(L"Could not add coach. Phone may already exist.");
        }

        void btnDeleteUser_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(L"User ID:", L"Delete User", L"", -1, -1);

            int userId;
            if (!Int32::TryParse(input, userId)) {
                showError(L"Invalid user ID.");
                return;
            }

            if (MessageBox::Show(
                L"Are you sure you want to delete this user?",
                L"Confirm delete",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Warning
            ) == System::Windows::Forms::DialogResult::No) {
                return;
            }

            bool ok = app->deleteUserFromUi(userId);

            if (ok)
                showSuccess(L"User deleted successfully.");
            else
                showError(L"User not found or cannot be deleted.");
        }

        void btnRescheduleSession_Click(Object^ sender, EventArgs^ e)
        {
            String^ s = Interaction::InputBox(L"Session ID:", L"Reschedule Session", L"", -1, -1);
            String^ d = Interaction::InputBox(L"New date YYYYMMDD:", L"Reschedule Session", L"", -1, -1);
            String^ t = Interaction::InputBox(L"New time HHMM:", L"Reschedule Session", L"", -1, -1);

            int sessionId;
            int date;
            int time;

            if (!Int32::TryParse(s, sessionId) ||
                !Int32::TryParse(d, date) ||
                !Int32::TryParse(t, time))
            {
                showError(L"Invalid input.");
                return;
            }

            bool ok = app->rescheduleSessionFromUi(sessionId, date, time);

            if (ok)
                showSuccess(L"Session rescheduled.");
            else
                showError(L"Could not reschedule session. Session not found, invalid date/time, or time is already occupied.");
        }

        void btnEditSessionNote_Click(Object^ sender, EventArgs^ e)
        {
            String^ s = Interaction::InputBox(L"Session ID:", L"Edit Session Note", L"", -1, -1);
            String^ note = Interaction::InputBox(L"New note:", L"Edit Session Note", L"", -1, -1);

            int sessionId;

            if (!Int32::TryParse(s, sessionId) || String::IsNullOrWhiteSpace(note)) {
                showError(L"Invalid input.");
                return;
            }

            if (app->editSessionNoteFromUi(sessionId, marshal_as<std::string>(note)))
                showSuccess(L"Session note updated.");
            else
                showError(L"Session not found.");
        }

        void btnGroupDancers_Click(Object^ sender, EventArgs^ e)
        {
            String^ g = Interaction::InputBox(L"Group ID:", L"Group Dancers", L"", -1, -1);

            int groupId;

            if (!Int32::TryParse(g, groupId)) {
                showError(L"Invalid group ID.");
                return;
            }

            showNormal(app->getGroupDancersText(groupId));
        }

        void btnEditStudioDescription_Click(Object^ sender, EventArgs^ e)
        {
            String^ text = Interaction::InputBox(
                L"New studio description:",
                L"Edit Studio Description",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(text)) {
                showError(L"Description cannot be empty.");
                return;
            }

            if (app->updateStudioDescriptionFromUi(marshal_as<std::string>(text)))
                showSuccess(L"Studio description updated.");
            else
                showError(L"Could not update description.");
        }

        void btnEditStudioRules_Click(Object^ sender, EventArgs^ e)
        {
            String^ text = Interaction::InputBox(
                L"New studio rules:",
                L"Edit Studio Rules",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(text)) {
                showError(L"Rules cannot be empty.");
                return;
            }

            if (app->updateStudioRulesFromUi(marshal_as<std::string>(text)))
                showSuccess(L"Studio rules updated.");
            else
                showError(L"Could not update rules.");
        }

        void btnEditStudioInstagram_Click(Object^ sender, EventArgs^ e)
        {
            String^ text = Interaction::InputBox(
                L"New Instagram link:",
                L"Edit Instagram",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(text)) {
                showError(L"Link cannot be empty.");
                return;
            }

            if (app->updateStudioInstagramFromUi(marshal_as<std::string>(text)))
                showSuccess(L"Instagram link updated.");
            else
                showError(L"Could not update link.");
        }

        void btnPendingJoinRequests_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getPendingJoinRequestsText());
        }

        void btnAllGroups_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getAllGroupsText());
        }

        void btnRenameGroup_Click(Object^ sender, EventArgs^ e)
        {
            String^ g = Interaction::InputBox(L"Group ID:", L"Edit Group Name", L"", -1, -1);
            String^ name = Interaction::InputBox(L"New group name:", L"Edit Group Name", L"", -1, -1);

            int groupId;
            if (!Int32::TryParse(g, groupId) || String::IsNullOrWhiteSpace(name)) {
                showError(L"Invalid input.");
                return;
            }

            if (app->renameGroupFromUi(groupId, marshal_as<std::string>(name)))
                showSuccess(L"Group renamed.");
            else
                showError(L"Group not found.");
        }

        void btnFilterCoaches_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->filterUsersByRoleText(ROLE_COACH));
        }

        void btnAllMemberships_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getAllMembershipsText());
        }

        void btnActiveMembershipsOnly_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getActiveMembershipsText());
        }

        void btnExpiredMemberships_Click(Object^ sender, EventArgs^ e)
        {
            showNormal(app->getExpiredMembershipsText());
        }

        void btnActivateMembership_Click(Object^ sender, EventArgs^ e)
        {
            String^ input = Interaction::InputBox(
                L"Membership ID:",
                L"Activate Membership",
                L"",
                -1,
                -1
            );

            int membershipId;

            if (!Int32::TryParse(input, membershipId)) {
                showError(L"Invalid membership ID.");
                return;
            }

            if (app->activateMembershipFromUi(membershipId))
                showSuccess(L"Membership activated.");
            else
                showError(L"Membership not found.");
        }

        void btnEditStudioTikTok_Click(Object^ sender, EventArgs^ e)
        {
            String^ text = Interaction::InputBox(
                L"New TikTok link:",
                L"Edit TikTok",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(text)) {
                showError(L"Link cannot be empty.");
                return;
            }

            if (app->updateStudioTikTokFromUi(marshal_as<std::string>(text)))
                showSuccess(L"TikTok updated.");
            else
                showError(L"Could not update TikTok.");
        }

         void btnAddStudioExtraInfoLink_Click(Object^ sender, EventArgs^ e)
        {
            String^ link = Interaction::InputBox(
                L"Extra info link:",
                L"Add Extra Info Link",
                L"",
                -1,
                -1
            );

            if (String::IsNullOrWhiteSpace(link)) {
                showError(L"Link cannot be empty.");
                return;
            }

            String^ note = Interaction::InputBox(
                L"Note for this link:",
                L"Add Extra Info Link",
                L"",
                -1,
                -1
            );

            if (app->addStudioExtraInfoLinkFromUi(
                marshal_as<std::string>(link),
                marshal_as<std::string>(note)
            ))
                showSuccess(L"Extra info link added.");
            else
                showError(L"Could not add link. Limit may be reached.");
        }

         void btnAvailableGroups_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getAvailableGroupsForJoinText());
         }

         void btnJoinGroupRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Enter group IDs separated by commas\nExample: 1,3,5",
                 L"Join Request",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(input)) {
                 showError(L"Group IDs required.");
                 return;
             }

             std::string raw = marshal_as<std::string>(input);

             std::stringstream ss(raw);

             std::vector<int> ids;

             std::string token;

             while (getline(ss, token, ',')) {

                 try {
                     ids.push_back(std::stoi(token));
                 }
                 catch (...) {
                 }
             }

             if (ids.empty()) {
                 showError(L"Invalid group IDs.");
                 return;
             }

             if (app->submitJoinRequestFromUi(
                 currentUserIndex,
                 ids
             ))
                 showSuccess(L"Request submitted.");
             else
                 showError(L"Could not submit request.");
         }

         void btnApproveJoinRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ requestInput = Interaction::InputBox(
                 L"Request ID:",
                 L"Approve Join Request",
                 L"",
                 -1,
                 -1
             );

             int requestId;

             if (!Int32::TryParse(requestInput, requestId)) {
                 showError(L"Invalid request ID.");
                 return;
             }

             String^ groupsInput = Interaction::InputBox(
                 L"Enter approved group IDs separated by commas.\nExample: 1,3,5",
                 L"Approve Groups",
                 L"",
                 -1,
                 -1
             );

             std::string raw = marshal_as<std::string>(groupsInput);
             std::stringstream ss(raw);
             std::string token;
             std::vector<int> approvedGroupIds;

             while (std::getline(ss, token, ',')) {
                 try {
                     approvedGroupIds.push_back(std::stoi(token));
                 }
                 catch (...) {
                 }
             }

             if (approvedGroupIds.empty()) {
                 showError(L"Invalid group list.");
                 return;
             }

             if (app->approveJoinRequestFromUi(requestId, approvedGroupIds)) {
                 showSuccess(L"Join request approved for selected groups.");
             }
             else {
                 showError(L"Could not approve join request.");
             }
         }

         void btnRejectJoinRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Request ID:",
                 L"Reject Request",
                 L"",
                 -1,
                 -1
             );

             int id;

             if (!Int32::TryParse(input, id)) {
                 showError(L"Invalid ID.");
                 return;
             }

             if (app->rejectJoinRequestFromUi(id))
                 showSuccess(L"Request rejected.");
             else
                 showError(L"Request not found.");
         }

         void btnPendingRegistrationRequests_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getPendingRegistrationRequestsText());
         }

         void btnApproveRegistrationRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ requestInput = Interaction::InputBox(
                 L"Request ID:",
                 L"Approve Registration",
                 L"",
                 -1,
                 -1
             );

             int requestId;

             if (!Int32::TryParse(requestInput, requestId)) {
                 showError(L"Invalid request ID.");
                 return;
             }

             String^ groupsInput = Interaction::InputBox(
                 L"Enter approved group IDs separated by commas.\nExample: 1,3,5",
                 L"Approve Groups",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(groupsInput)) {
                 showError(L"At least one group must be approved.");
                 return;
             }

             std::string raw = marshal_as<std::string>(groupsInput);
             std::stringstream ss(raw);
             std::string token;
             std::vector<int> approvedGroupIds;

             while (std::getline(ss, token, ',')) {
                 try {
                     approvedGroupIds.push_back(std::stoi(token));
                 }
                 catch (...) {
                 }
             }

             if (approvedGroupIds.empty()) {
                 showError(L"Invalid group list.");
                 return;
             }

             if (app->approveRegistrationRequestFromUi(requestId, approvedGroupIds)) {
                 showSuccess(L"Registration approved for selected groups.");
             }
             else {
                 showError(L"Could not approve registration. Check request ID and groups.");
             }
         }

         void btnRejectRegistrationRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(L"Request ID:", L"Reject Registration", L"", -1, -1);

             int id;
             if (!Int32::TryParse(input, id)) {
                 showError(L"Invalid ID.");
                 return;
             }

             if (app->rejectRegistrationRequestFromUi(id))
                 showSuccess(L"Registration rejected.");
             else
                 showError(L"Registration request not found.");
         }

         void btnAddUserToEvent_Click(Object^ sender, EventArgs^ e)
         {
             String^ eId = Interaction::InputBox(L"Event ID:", L"Add User To Event", L"", -1, -1);
             String^ uId = Interaction::InputBox(L"User ID:", L"Add User To Event", L"", -1, -1);

             int eventId, userId;
             if (!Int32::TryParse(eId, eventId) || !Int32::TryParse(uId, userId)) {
                 showError(L"Invalid IDs.");
                 return;
             }

             if (app->addUserToEventFromUi(eventId, userId))
                 showSuccess(L"User added to event.");
             else
                 showError(L"Could not add user.");
         }

         void btnAddGroupToEvent_Click(Object^ sender, EventArgs^ e)
         {
             String^ eId = Interaction::InputBox(L"Event ID:", L"Add Group To Event", L"", -1, -1);
             String^ gId = Interaction::InputBox(L"Group ID:", L"Add Group To Event", L"", -1, -1);

             int eventId, groupId;
             if (!Int32::TryParse(eId, eventId) || !Int32::TryParse(gId, groupId)) {
                 showError(L"Invalid IDs.");
                 return;
             }

             if (app->addGroupToEventFromUi(eventId, groupId))
                 showSuccess(L"Group added to event.");
             else
                 showError(L"Could not add group.");
         }

         void btnAddAllDancersToEvent_Click(Object^ sender, EventArgs^ e)
         {
             String^ eId = Interaction::InputBox(L"Event ID:", L"Add All Dancers", L"", -1, -1);

             int eventId;
             if (!Int32::TryParse(eId, eventId)) {
                 showError(L"Invalid event ID.");
                 return;
             }

             if (app->addAllDancersToEventFromUi(eventId))
                 showSuccess(L"All dancers added to event.");
             else
                 showError(L"Could not add dancers.");
         }

         void btnRemoveUserFromEvent_Click(Object^ sender, EventArgs^ e)
         {
             String^ eId = Interaction::InputBox(L"Event ID:", L"Remove User From Event", L"", -1, -1);
             String^ uId = Interaction::InputBox(L"User ID:", L"Remove User From Event", L"", -1, -1);

             int eventId, userId;
             if (!Int32::TryParse(eId, eventId) || !Int32::TryParse(uId, userId)) {
                 showError(L"Invalid IDs.");
                 return;
             }

             if (app->removeUserFromEventFromUi(eventId, userId))
                 showSuccess(L"User removed from event.");
             else
                 showError(L"User not found in event.");
         }

         void btnShowEventParticipants_Click(Object^ sender, EventArgs^ e)
         {
             String^ eId = Interaction::InputBox(L"Event ID:", L"Event Participants", L"", -1, -1);

             int eventId;
             if (!Int32::TryParse(eId, eventId)) {
                 showError(L"Invalid event ID.");
                 return;
             }

             showNormal(app->getEventParticipantsText(eventId));
         }

         void btnCreateGroup_Click(Object^ sender, EventArgs^ e)
         {
             String^ name = Interaction::InputBox(L"Group name:", L"Create Group", L"", -1, -1);
             String^ coach = Interaction::InputBox(L"Coach/Admin user ID:", L"Create Group", L"", -1, -1);
             String^ capacityText = Interaction::InputBox(L"Capacity:", L"Create Group", L"12", -1, -1);

             int coachId;
             int capacity;

             if (String::IsNullOrWhiteSpace(name) ||
                 !Int32::TryParse(coach, coachId) ||
                 !Int32::TryParse(capacityText, capacity))
             {
                 showError(L"Invalid input.");
                 return;
             }

             if (app->createGroupFromUi(
                 marshal_as<std::string>(name),
                 coachId,
                 0,
                 capacity,
                 0
             ))
                 showSuccess(L"Group created.");
             else
                 showError(L"Could not create group.");
         }
         void btnAddUserToGroup_Click(Object^ sender, EventArgs^ e)
         {
             String^ user = Interaction::InputBox(L"Dancer user ID:", L"Assign Dancer To Group", L"", -1, -1);
             String^ group = Interaction::InputBox(L"Group ID:", L"Assign Dancer To Group", L"", -1, -1);

             int userId;
             int groupId;

             if (!Int32::TryParse(user, userId) ||
                 !Int32::TryParse(group, groupId))
             {
                 showError(L"Invalid input.");
                 return;
             }

             if (app->addUserToGroupFromUi(userId, groupId))
                 showSuccess(L"Dancer assigned to group.");
             else
                 showError(L"Could not assign dancer.");
         }

         void btnCloseGroup_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(L"Group ID:", L"Close Group", L"", -1, -1);

             int groupId;
             if (!Int32::TryParse(input, groupId)) {
                 showError(L"Invalid group ID.");
                 return;
             }

             if (app->setGroupClosedFromUi(groupId, true))
                 showSuccess(L"Group closed.");
             else
                 showError(L"Group not found.");
         }

         void btnOpenGroup_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(L"Group ID:", L"Open Group", L"", -1, -1);

             int groupId;
             if (!Int32::TryParse(input, groupId)) {
                 showError(L"Invalid group ID.");
                 return;
             }

             if (app->setGroupClosedFromUi(groupId, false))
                 showSuccess(L"Group opened.");
             else
                 showError(L"Group not found.");
         }

         void btnDashboardStats_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getDashboardStatsText());
         }

         void btnEditGroupDescription_Click(Object^ sender, EventArgs^ e)
         {
             String^ idInput = Interaction::InputBox(L"Group ID:", L"Edit Group Description", L"", -1, -1);
             String^ textInput = Interaction::InputBox(L"New description:", L"Edit Group Description", L"", -1, -1);

             int groupId;

             if (!Int32::TryParse(idInput, groupId) || String::IsNullOrWhiteSpace(textInput)) {
                 showError(L"Invalid input.");
                 return;
             }

             if (app->updateGroupDescriptionFromUi(groupId, marshal_as<std::string>(textInput)))
                 showSuccess(L"Group description updated.");
             else
                 showError(L"Could not update description.");
         }

         void btnEditGroupRules_Click(Object^ sender, EventArgs^ e)
         {
             String^ idInput = Interaction::InputBox(L"Group ID:", L"Edit Group Rules", L"", -1, -1);
             String^ textInput = Interaction::InputBox(L"New rules:", L"Edit Group Rules", L"", -1, -1);

             int groupId;

             if (!Int32::TryParse(idInput, groupId) || String::IsNullOrWhiteSpace(textInput)) {
                 showError(L"Invalid input.");
                 return;
             }

             if (app->updateGroupRulesFromUi(groupId, marshal_as<std::string>(textInput)))
                 showSuccess(L"Group rules updated.");
             else
                 showError(L"Could not update rules.");
         }

         void btnRemoveDancerFromGroup_Click(Object^ sender, EventArgs^ e)
         {
             String^ userInput = Interaction::InputBox(L"Dancer user ID:", L"Remove Dancer From Group", L"", -1, -1);
             String^ groupInput = Interaction::InputBox(L"Group ID:", L"Remove Dancer From Group", L"", -1, -1);

             int userId;
             int groupId;

             if (!Int32::TryParse(userInput, userId) ||
                 !Int32::TryParse(groupInput, groupId)) {
                 showError(L"Invalid input.");
                 return;
             }

             if (app->removeDancerFromGroupFromUi(userId, groupId))
                 showSuccess(L"Dancer removed from group.");
             else
                 showError(L"Could not remove dancer from group.");
         }

         void btnMembershipTypes_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getMembershipTypesText());
         }

         void btnStylesInfo_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getStylesInfoText());
         }

         void btnEditStyleInfo_Click(Object^ sender, EventArgs^ e)
         {
             String^ styleInput = Interaction::InputBox(
                 L"Choose style:\n"
                 L"1 - Contemporary\n"
                 L"2 - Heels\n"
                 L"3 - Jazz Funk\n"
                 L"4 - Jazz Open\n"
                 L"5 - Lady Style\n"
                 L"6 - Show Group\n"
                 L"7 - Stretching & Acrobatics\n"
                 L"8 - Soft Stretching",
                 L"Edit Style Info",
                 L"",
                 -1,
                 -1
             );

             int styleNumber;

             if (!Int32::TryParse(styleInput, styleNumber)) {
                 showError(L"Invalid style number.");
                 return;
             }

             String^ textInput = Interaction::InputBox(
                 L"New style description:",
                 L"Edit Style Info",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(textInput)) {
                 showError(L"Description cannot be empty.");
                 return;
             }

             if (app->updateStyleInfoFromUi(styleNumber, marshal_as<std::string>(textInput)))
                 showSuccess(L"Style info updated.");
             else
                 showError(L"Could not update style info.");
         }

         void btnAddCompetitionPhotoLink_Click(Object^ sender, EventArgs^ e)
         {
             String^ link = Interaction::InputBox(
                 L"Competition photo link:",
                 L"Add Competition Photo Link",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(link)) {
                 showError(L"Link cannot be empty.");
                 return;
             }

             String^ note = Interaction::InputBox(
                 L"Note for this link:",
                 L"Add Competition Photo Link",
                 L"",
                 -1,
                 -1
             );

             if (app->addCompetitionPhotoLinkFromUi(
                 marshal_as<std::string>(link),
                 marshal_as<std::string>(note)
             ))
                 showSuccess(L"Competition photo link added.");
             else
                 showError(L"Could not add link. Limit may be reached.");
         }

         void btnShowWaitlistRequests_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getWaitlistRequestsText());
         }

         void btnApproveWaitlistRequest_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Request ID:",
                 L"Approve Waitlist Request",
                 L"",
                 -1,
                 -1
             );

             int id;

             if (!Int32::TryParse(input, id)) {
                 showError(L"Invalid request ID.");
                 return;
             }

             if (app->approveWaitlistRequestFromUi(id))
                 showSuccess(L"Waitlist request approved.");
             else
                 showError(L"Could not approve waitlist request.");
         }

         void btnMarkAttendance_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Dancer user ID:",
                 L"Mark Attendance",
                 L"",
                 -1,
                 -1
             );

             int userId;

             if (!Int32::TryParse(input, userId)) {
                 showError(L"Invalid user ID.");
                 return;
             }

             if (app->markAttendanceFromUi(userId))
                 showSuccess(L"Attendance marked. Membership updated.");
             else
                 showError(L"Could not mark attendance. No active membership found.");
         }

         void btnMembershipHistory_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getMembershipHistoryText(currentUserIndex));
         }

         void btnEventHistory_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getEventHistoryText(currentUserIndex));
         }

         void btnStudioMedia_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getStudioMediaText());
         }

         void btnAnnouncements_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getAnnouncementsText());
         }

         void btnAddAnnouncement_Click(Object^ sender, EventArgs^ e)
         {
             String^ title = Interaction::InputBox(
                 L"Announcement title:",
                 L"Add Announcement",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(title)) {
                 showError(L"Title required.");
                 return;
             }

             String^ text = Interaction::InputBox(
                 L"Announcement text:",
                 L"Add Announcement",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(text)) {
                 showError(L"Text required.");
                 return;
             }

             if (app->addAnnouncementFromUi(
                 marshal_as<std::string>(title),
                 marshal_as<std::string>(text)
             ))
             {
                 showSuccess(L"Announcement added.");
             }
             else {
                 showError(L"Could not add announcement.");
             }
         }

         void btnDeleteAnnouncement_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Announcement ID:",
                 L"Delete Announcement",
                 L"",
                 -1,
                 -1
             );

             int id;

             if (!Int32::TryParse(input, id)) {
                 showError(L"Invalid ID.");
                 return;
             }

             if (app->deleteAnnouncementFromUi(id))
                 showSuccess(L"Announcement deleted.");
             else
                 showError(L"Announcement not found.");
         }

         void showAnnouncementsSubMenu(Object^ sender, EventArgs^ e)
         {
             panelSubMenu->Controls->Clear();

             Label^ title = gcnew Label();
             title->Text = L"ANNOUNCEMENTS";
             title->Location = Point(10, 10);
             title->AutoSize = true;
             title->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
             panelSubMenu->Controls->Add(title);

             int y = 45;
             System::Drawing::Size size = Drawing::Size(220, 36);

             Button^ bView = createButton(L"View Announcements", 10, y, size);
             bView->Click += gcnew EventHandler(this, &MainForm::btnAnnouncements_Click);
             panelSubMenu->Controls->Add(bView);
             y += 45;

             Button^ bAdd = createButton(L"Add Announcement", 10, y, size);
             bAdd->Click += gcnew EventHandler(this, &MainForm::btnAddAnnouncement_Click);
             panelSubMenu->Controls->Add(bAdd);
             y += 45;

             Button^ bDelete = createButton(L"Delete Announcement", 10, y, size);
             bDelete->Click += gcnew EventHandler(this, &MainForm::btnDeleteAnnouncement_Click);
             panelSubMenu->Controls->Add(bDelete);

             applyThemeToAll();
         }

         void btnDeleteCompetitionPhotoLink_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Link number to delete:",
                 L"Delete Competition Photo Link",
                 L"",
                 -1,
                 -1
             );

             int index;

             if (!Int32::TryParse(input, index)) {
                 showError(L"Invalid number.");
                 return;
             }

             if (app->deleteCompetitionPhotoLinkFromUi(index))
                 showSuccess(L"Competition photo link deleted.");
             else
                 showError(L"Link not found.");
         }

         void btnDeleteStudioExtraInfoLink_Click(Object^ sender, EventArgs^ e)
         {
             String^ input = Interaction::InputBox(
                 L"Link number to delete:",
                 L"Delete Extra Info Link",
                 L"",
                 -1,
                 -1
             );

             int index;

             if (!Int32::TryParse(input, index)) {
                 showError(L"Invalid number.");
                 return;
             }

             if (app->deleteStudioExtraInfoLinkFromUi(index))
                 showSuccess(L"Extra info link deleted.");
             else
                 showError(L"Link not found.");
         }

         void btnMyInstagram_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getUserInstagramText(currentUserIndex));
         }

         void btnEditMyInstagram_Click(Object^ sender, EventArgs^ e)
         {
             String^ link = Interaction::InputBox(
                 L"New Instagram link:",
                 L"Edit My Instagram",
                 L"",
                 -1,
                 -1
             );

             if (String::IsNullOrWhiteSpace(link)) {
                 showError(L"Link cannot be empty.");
                 return;
             }

             if (app->updateUserInstagramFromUi(currentUserIndex, marshal_as<std::string>(link)))
                 showSuccess(L"Instagram updated.");
             else
                 showError(L"Could not update Instagram.");
         }

         void btnCoachSessions_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getCoachSessionsText(currentUserIndex));
         }

         void btnMyCalendar_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getMonthlyCalendarText(currentUserIndex));
         }

         void btnCoachesInfo_Click(Object^ sender, EventArgs^ e)
         {
             showNormal(app->getCoachesInfoText());
         }

         void btnMarkAttendanceUi_Click(Object^ sender, EventArgs^ e)
         {
             String^ s = Interaction::InputBox(
                 L"Session ID:",
                 L"Mark Attendance",
                 L"",
                 -1,
                 -1
             );

             if (!Int32::TryParse(s, attendanceSessionId)) {
                 showError(L"Invalid session ID.");
                 return;
             }

             std::vector<int> dancerIds = app->getSessionDancerIds(attendanceSessionId);

             if (dancerIds.empty()) {
                 showError(L"No dancers found for this session.");
                 return;
             }

             attendanceForm = gcnew Form();
             attendanceForm->Text = L"Mark Attendance";
             attendanceForm->Width = 420;
             attendanceForm->Height = 500;
             attendanceForm->StartPosition = FormStartPosition::CenterParent;

             attendanceList = gcnew CheckedListBox();
             attendanceList->Dock = DockStyle::Top;
             attendanceList->Height = 390;

             for (int id : dancerIds) {
                 std::string itemText =
                     std::to_string(id) + " | " + app->getUserNameById(id);

                 attendanceList->Items->Add(gcnew String(itemText.c_str()), true);
             }

             Button^ save = gcnew Button();
             save->Text = L"Save Attendance";
             save->Dock = DockStyle::Bottom;
             save->Height = 40;
             save->Click += gcnew EventHandler(this, &MainForm::btnSaveAttendance_Click);

             attendanceForm->Controls->Add(attendanceList);
             attendanceForm->Controls->Add(save);

             attendanceForm->ShowDialog();
         }

         void btnSaveAttendance_Click(Object^ sender, EventArgs^ e)
         {
             std::vector<int> presentIds;

             for (int i = 0; i < attendanceList->Items->Count; ++i) {
                 if (attendanceList->GetItemChecked(i)) {
                     String^ text = attendanceList->Items[i]->ToString();
                     std::string native = marshal_as<std::string>(text);

                     size_t pos = native.find('|');
                     if (pos == std::string::npos)
                         continue;

                     int userId = atoi(native.substr(0, pos).c_str());
                     presentIds.push_back(userId);
                 }
             }

             if (presentIds.empty()) {
                 showError(L"No dancers selected.");
                 return;
             }

             if (app->markAttendanceBatchFromUi(attendanceSessionId, presentIds)) {
                 showSuccess(L"Attendance saved. Memberships updated.");

                 if (attendanceForm != nullptr)
                     attendanceForm->Close();
             }
             else {
                 showError(L"Could not save attendance. Check active memberships.");
             }
         }

         void btnEditSeasonDates_Click(Object^ sender, EventArgs^ e)
         {
             String^ startInput = Interaction::InputBox(
                 L"Season start date YYYYMMDD:",
                 L"Edit Season Dates",
                 L"",
                 -1,
                 -1
             );

             String^ endInput = Interaction::InputBox(
                 L"Season end date YYYYMMDD:",
                 L"Edit Season Dates",
                 L"",
                 -1,
                 -1
             );

             int startDate;
             int endDate;

             if (!Int32::TryParse(startInput, startDate) ||
                 !Int32::TryParse(endInput, endDate))
             {
                 showError(L"Invalid date.");
                 return;
             }

             if (app->updateSeasonDatesFromUi(startDate, endDate))
                 showSuccess(L"Season dates updated.");
             else
                 showError(L"Could not update season dates.");
         }

         void buttonHoverEnter(Object^ sender, EventArgs^ e)
         {
             Button^ b =
                 safe_cast<Button^>(sender);

             if (darkTheme)
             {
                 b->BackColor =
                     Color::FromArgb(60, 72, 102);
             }
             else
             {
                 b->BackColor =
                     Color::FromArgb(255, 235, 228);
             }
         }

         void buttonHoverLeave(Object^ sender, EventArgs^ e)
         {
             Button^ b =
                 safe_cast<Button^>(sender);

             if (darkTheme)
             {
                 b->BackColor =
                     Color::FromArgb(38, 48, 72);
             }
             else
             {
                 b->BackColor =
                     Color::White;
             }
         }

    };

}
