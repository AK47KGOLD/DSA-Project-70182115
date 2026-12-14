#include <iostream>
#include <string>

#include "manager/VotingManager.h"

using namespace std;

int main() {
    const char* dbPassword = std::getenv("MYSQL_PASSWORD");

    if (dbPassword == nullptr) {
        std::cerr << "MYSQL_PASSWORD environment variable is not set.\n";
        return 1;
    }

    OnlineVotingDSManager system(
        "127.0.0.1",
        "root",
        dbPassword,
        "online_voting_system",
        3306
    );

    int choice;
    while (true) {
        cout << "\n================ ONLINE VOTING SYSTEM ================\n"
             << "--- INSERT (ALL ENTITIES) ---\n"
             << "1.  Register New Voter (VOTER - 18+ Check)\n"
             << "2.  Add Political Party (PARTY)\n"
             << "3.  Register Candidate & Qualification (CANDIDATE)\n"
             << "4.  Create New Election (ELECTION)\n"
             << "5.  Enroll Voter in Election (PARTICIPATES_IN)\n"
             << "6.  Assign Candidate to Election (CONTESTS_IN)\n"
             << "7.  Add New Admin & Contact (ADMIN)\n"
             << "--- VOTING & DATA STRUCTURES ---\n"
             << "8.  Enqueue Voter & Cast Vote (FIFO Queue + CASTS_VOTE)\n"
             << "9.  Display Live Leaderboard (Max-Heap)\n"
             << "10. Update Election Status (Stack Push)\n"
             << "11. Undo Last Election Status Change (Stack Pop)\n"
             << "12. View Audit Logs (Singly Linked List)\n"
             << "--- UPDATE & DELETE ---\n"
             << "13. Update Voter Details (Email & Constituency)\n"
             << "14. Update Candidate Details (Manifesto & Party)\n"
             << "15. Remove Voter Enrollment from Election\n"
             << "16. Delete Voter\n"
             << "17. Delete Candidate\n"
             << "--- DISPLAY TABLES ---\n"
             << "18. Display All Voters\n"
             << "19. Display All Political Parties\n"
             << "20. Display All Candidates\n"
             << "21. Display All Elections\n"
             << "22. Display Enrolled Voters for an Election\n"
             << "23. Display All Cast Ballots\n"
             << "0.  Exit\n"
             << "======================================================\n"
             << "Enter choice: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            string id, fname, lname, dob, email, constituency;
            int admin_id;
            cout << "Enter CNIC (XXXXX-XXXXXXX-X): "; cin >> id;
            cout << "First Name: "; cin >> fname;
            cout << "Last Name: "; cin >> lname;
            cout << "Date of Birth (YYYY-MM-DD, must be 18+): "; cin >> dob;
            cout << "Email: "; cin >> email;
            cin.ignore();
            cout << "Constituency: "; getline(cin, constituency);
            cout << "Verifying Admin ID: "; cin >> admin_id;
            system.registerVoter(id, fname, lname, dob, email, constituency, admin_id);
        }
        else if (choice == 2) {
            int pid, admin_id;
            string pname, symbol, city, address;
            cout << "Party ID: "; cin >> pid;
            cin.ignore();
            cout << "Party Name: "; getline(cin, pname);
            cout << "Election Symbol: "; getline(cin, symbol);
            cout << "Headquarters City: "; getline(cin, city);
            cout << "Headquarters Address: "; getline(cin, address);
            cout << "Admin ID: "; cin >> admin_id;
            system.addParty(pid, pname, symbol, city, address, admin_id);
        }
        else if (choice == 3) {
            int cid, pid, admin_id;
            string fname, lname, manifesto, qual;
            cout << "Candidate ID: "; cin >> cid;
            cout << "First Name: "; cin >> fname;
            cout << "Last Name: "; cin >> lname;
            cin.ignore();
            cout << "Manifesto (or press Enter to skip): "; getline(cin, manifesto);
            cout << "Qualification (or press Enter to skip): "; getline(cin, qual);
            cout << "Party ID (0 for Independent): "; cin >> pid;
            cout << "Admin ID: "; cin >> admin_id;
            system.registerCandidate(cid, fname, lname, manifesto, pid, qual, admin_id);
        }
        else if (choice == 4) {
            int eid, admin_id;
            string title, edate, stime, etime, status;
            cout << "Election ID: "; cin >> eid;
            cin.ignore();
            cout << "Election Title: "; getline(cin, title);
            cout << "Election Date (YYYY-MM-DD): "; cin >> edate;
            cout << "Start Time (HH:MM:SS): "; cin >> stime;
            cout << "End Time (HH:MM:SS): "; cin >> etime;
            cout << "Status (Upcoming/Active/Closed): "; cin >> status;
            cout << "Admin ID: "; cin >> admin_id;
            system.createElection(eid, title, edate, stime, etime, status, admin_id);
        }
        else if (choice == 5) {
            string vid;
            int eid, admin_id;
            cout << "Enter CNIC (XXXXX-XXXXXXX-X): "; cin >> vid;
            cout << "Election ID: "; cin >> eid;
            cout << "Admin ID: "; cin >> admin_id;
            system.enrollVoterInElection(vid, eid, admin_id);
        }
        else if (choice == 6) {
            int cid, eid, admin_id;
            cout << "Candidate ID: "; cin >> cid;
            cout << "Election ID: "; cin >> eid;
            cout << "Admin ID: "; cin >> admin_id;
            system.assignCandidateToElection(cid, eid, admin_id);
        }
        else if (choice == 7) {
            int new_aid, act_aid;
            string uname, role, contact;
            cout << "New Admin ID: "; cin >> new_aid;
            cout << "Username: "; cin >> uname;
            cin.ignore();
            cout << "Role (Super Admin / Election Officer / Auditor): "; getline(cin, role);
            cout << "Contact Number (or Enter to skip): "; getline(cin, contact);
            cout << "Creating Admin ID: "; cin >> act_aid;
            system.addAdmin(new_aid, uname, role, contact, act_aid);
        }
        else if (choice == 8) {
            string vid;
            int eid, cid, admin_id;
            cout << "Enter CNIC (XXXXX-XXXXXXX-X): "; cin >> vid;
            cout << "Election ID: "; cin >> eid;
            system.enqueueVoter(vid, eid);
            cout << "Candidate ID to vote for: "; cin >> cid;
            cout << "Verifying Admin ID: "; cin >> admin_id;
            system.processNextVote(cid, admin_id, "10.0.0.55");
        }
        else if (choice == 9) {
            int eid;
            cout << "Election ID: "; cin >> eid;
            system.displayLeaderboardMaxHeap(eid);
        }
        else if (choice == 10) {
            int eid, admin_id;
            string status;
            cout << "Election ID: "; cin >> eid;
            cout << "New Status (Upcoming/Active/Closed): "; cin >> status;
            cout << "Admin ID: "; cin >> admin_id;
            system.updateElectionStatus(eid, status, admin_id, "10.0.0.55");
        }
        else if (choice == 11) {
            system.undoLastAdminAction("10.0.0.55");
        }
        else if (choice == 12) {
            int limit;
            cout << "Number of logs to display: "; cin >> limit;
            system.showAuditLogs(limit);
        }
        else if (choice == 13) {
            string vid, email, constituency;
            int admin_id;
            cout << "Enter Voter CNIC (XXXXX-XXXXXXX-X): "; cin >> vid;
            cout << "New Email: "; cin >> email;
            cin.ignore();
            cout << "New Constituency: "; getline(cin, constituency);
            cout << "Admin ID: "; cin >> admin_id;
            system.updateVoterDetails(vid, email, constituency, admin_id);
        }
        else if (choice == 14) {
            int cid, pid, admin_id;
            string manifesto;
            cout << "Candidate ID: "; cin >> cid;
            cin.ignore();
            cout << "New Manifesto (or Enter for NULL): "; getline(cin, manifesto);
            cout << "New Party ID (0 for Independent): "; cin >> pid;
            cout << "Admin ID: "; cin >> admin_id;
            system.updateCandidateDetails(cid, manifesto, pid, admin_id);
        }
        else if (choice == 15) {
            string vid;
            int eid, admin_id;
            cout << "Enter Voter CNIC (XXXXX-XXXXXXX-X): "; cin >> vid;
            cout << "Election ID to remove from: "; cin >> eid;
            cout << "Admin ID: "; cin >> admin_id;
            system.removeVoterFromElection(vid, eid, admin_id);
        }
        else if (choice == 16) {
            string vid;
            int admin_id;
            cout << "Enter Voter CNIC to delete (XXXXX-XXXXXXX-X): "; cin >> vid;
            cout << "Admin ID: "; cin >> admin_id;
            system.deleteVoter(vid, admin_id);
        }
        else if (choice == 17) {
            int cid, admin_id;
            cout << "Candidate ID to delete: "; cin >> cid;
            cout << "Admin ID: "; cin >> admin_id;
            system.deleteCandidate(cid, admin_id);
        }
        else if (choice == 18) {
            system.displayAllVoters();
        }
        else if (choice == 19) {
            system.displayAllParties();
        }
        else if (choice == 20) {
            system.displayAllCandidates();
        }
        else if (choice == 21) {
            system.displayAllElections();
        }
        else if (choice == 22) {
            int eid;
            cout << "Election ID: "; cin >> eid;
            system.displayElectionEnrollments(eid);
        }
        else if (choice == 23) {
            system.displayCastVotes();
        }
        else {
            cout << "[ERROR] Invalid choice. Try again.\n";
        }
    }

    return 0;
}