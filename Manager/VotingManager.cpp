#include "VotingManager.h"
#include "../Validation/Validators.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace std;

string OnlineVotingDSManager::makeCompositeKey(const string& id1, int id2) {
    return id1 + "_" + to_string(id2);
}

string OnlineVotingDSManager::escapeString(const string& input) {
    string escaped;
    escaped.resize(input.length() * 2 + 1);
    unsigned long len = mysql_real_escape_string(conn, &escaped[0], input.c_str(), input.length());
    escaped.resize(len);
    return escaped;
}

int OnlineVotingDSManager::getNextLogSequence(int admin_id) {
    string q = "SELECT COALESCE(MAX(Log_Sequence_No), 0) + 1 FROM audit_log WHERE Admin_ID = " + to_string(admin_id);
    if (mysql_query(conn, q.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);
        int nextSeq = (row && row[0]) ? stoi(row[0]) : 1;
        mysql_free_result(res);
        return nextSeq;
    }
    return 1;
}

void OnlineVotingDSManager::recordAuditLog(int admin_id, const string& action_type, const string& ip_address) {
    if (!adminIdSet.count(admin_id)) {
        cerr << "[AUDIT WARNING] Admin #" << admin_id << " does not exist; audit log skipped.\n";
        return;
    }
    int nextSeq = getNextLogSequence(admin_id);
    string safeAction = escapeString(action_type);
    string safeIp = escapeString(ip_address);

    string queryLog = "INSERT INTO audit_log (Admin_ID, Log_Sequence_No, Action_Type, IP_Address) VALUES ("
                      + to_string(admin_id) + ", " + to_string(nextSeq) + ", '"
                      + safeAction + "', '" + safeIp + "')";

    if (mysql_query(conn, queryLog.c_str()) == 0) {
        auditList.append(admin_id, nextSeq, action_type, "JUST_NOW", ip_address);
    } else {
        cerr << "[DB ERROR - audit_log] " << mysql_error(conn) << "\n";
    }
}

OnlineVotingDSManager::OnlineVotingDSManager(const char* host, const char* user, const char* pass, const char* db, unsigned int port) {
    conn = mysql_init(nullptr);
    if (!mysql_real_connect(conn, host, user, pass, db, port, nullptr, 0)) {
        cerr << "[DB CONNECTION ERROR] " << mysql_error(conn) << "\n";
        exit(1);
    }
    loadFromDatabase();
}

OnlineVotingDSManager::~OnlineVotingDSManager() {
    if (conn) {
        mysql_close(conn);
    }
}

void OnlineVotingDSManager::loadFromDatabase() {
    voterHashTable.clear();
    adminIdSet.clear();
    partyIdSet.clear();
    candidateIdSet.clear();
    electionIdSet.clear();
    eligibleParticipantSet.clear();
    contestingCandidateSet.clear();
    votedHashSet.clear();

    if (mysql_query(conn, "SELECT Admin_ID FROM admin") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) adminIdSet.insert(stoi(row[0]));
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Party_ID FROM party") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) partyIdSet.insert(stoi(row[0]));
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Candidate_ID FROM candidate") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) candidateIdSet.insert(stoi(row[0]));
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Election_ID FROM election") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) electionIdSet.insert(stoi(row[0]));
        mysql_free_result(res);
    }

    string voterQuery = "SELECT Voter_ID, First_Name, Last_Name, DOB, Email, Constituency, "
                        "CAST(Has_Voted AS UNSIGNED), Admin_ID, Verification_Date FROM voter";
    if (mysql_query(conn, voterQuery.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            Voter v;
            v.voter_id = row[0];
            v.first_name = row[1];
            v.last_name = row[2];
            v.dob = row[3];
            v.email = row[4];
            v.constituency = row[5];
            v.has_voted = (stoi(row[6]) == 1);
            v.admin_id = stoi(row[7]);
            v.verification_date = row[8];
            voterHashTable[v.voter_id] = v;
        }
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Voter_ID, Election_ID FROM participates_in") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            eligibleParticipantSet.insert(makeCompositeKey(row[0], stoi(row[1])));
        }
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Candidate_ID, Election_ID FROM contests_in") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            contestingCandidateSet.insert(makeCompositeKey(row[0], stoi(row[1])));
        }
        mysql_free_result(res);
    }

    string voteQuery = "SELECT cv.Voter_ID, ci.Election_ID "
                       "FROM casts_vote cv "
                       "JOIN contests_in ci ON cv.Candidate_ID = ci.Candidate_ID";
    if (mysql_query(conn, voteQuery.c_str()) == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            votedHashSet.insert(makeCompositeKey(row[0], stoi(row[1])));
        }
        mysql_free_result(res);
    }

    if (mysql_query(conn, "SELECT Admin_ID, Log_Sequence_No, Action_Type, Timestamp, IP_Address FROM audit_log ORDER BY Timestamp ASC, Log_Sequence_No ASC") == 0) {
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            auditList.append(stoi(row[0]), stoi(row[1]), row[2], row[3], row[4]);
        }
        mysql_free_result(res);
    }

    cout << "[INIT] Loaded " << adminIdSet.size() << " admins, "
         << partyIdSet.size() << " parties, "
         << candidateIdSet.size() << " candidates, "
         << electionIdSet.size() << " elections, "
         << voterHashTable.size() << " voters & "
         << votedHashSet.size() << " cast ballots.\n";
}

// ==================== INSERT OPERATIONS ====================

bool OnlineVotingDSManager::addAdmin(int new_admin_id, const string& username, const string& role,
                                     const string& contact_number, int acting_admin_id, const string& ip_address) {
    if (adminIdSet.count(new_admin_id)) {
        cout << "[CONSTRAINT ERROR] Admin_ID #" << new_admin_id << " already exists (PRIMARY KEY).\n";
        return false;
    }
    if (!isValidAdminRole(role)) {
        cout << "[CONSTRAINT ERROR] Role must be 'Super Admin', 'Election Officer', or 'Auditor'.\n";
        return false;
    }

    string q = "INSERT INTO admin (Admin_ID, Username, Role) VALUES ("
               + to_string(new_admin_id) + ", '" + escapeString(username) + "', '" + escapeString(role) + "')";

    if (mysql_query(conn, q.c_str()) == 0) {
        adminIdSet.insert(new_admin_id);
        if (!contact_number.empty()) {
            string qc = "INSERT INTO admin_contact (Admin_ID, Contact_Number) VALUES ("
                        + to_string(new_admin_id) + ", '" + escapeString(contact_number) + "')";
            if (mysql_query(conn, qc.c_str()) != 0) {
                cerr << "[DB WARNING - admin_contact] " << mysql_error(conn) << "\n";
            }
        }
        recordAuditLog(acting_admin_id, "ADD_ADMIN_" + to_string(new_admin_id), ip_address);
        cout << "[INSERT] Admin '" << username << "' (#" << new_admin_id << ") created.\n";
        return true;
    } else {
        cerr << "[DB ERROR - admin] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::addParty(int party_id, const string& party_name, const string& symbol,
                                     const string& hq_city, const string& hq_address,
                                     int admin_id, const string& ip_address) {
    if (partyIdSet.count(party_id)) {
        cout << "[CONSTRAINT ERROR] Party_ID #" << party_id << " already exists (PRIMARY KEY).\n";
        return false;
    }
    if (!adminIdSet.count(admin_id)) {
        cout << "[FK ERROR] Admin_ID #" << admin_id << " does not exist.\n";
        return false;
    }

    string query = "INSERT INTO party (Party_ID, Party_Name, Election_Symbol, Headquarters_City, Headquarters_Address) VALUES ("
                   + to_string(party_id) + ", '" + escapeString(party_name) + "', '"
                   + escapeString(symbol) + "', '" + escapeString(hq_city) + "', '"
                   + escapeString(hq_address) + "')";

    if (mysql_query(conn, query.c_str()) == 0) {
        partyIdSet.insert(party_id);
        recordAuditLog(admin_id, "ADD_PARTY_" + to_string(party_id), ip_address);
        cout << "[INSERT] Party '" << party_name << "' added successfully.\n";
        return true;
    } else {
        cerr << "[DB ERROR - party] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::registerCandidate(int candidate_id, const string& first_name, const string& last_name,
                                              const string& manifesto, int party_id, const string& qualification,
                                              int admin_id, const string& ip_address) {
    if (candidateIdSet.count(candidate_id)) {
        cout << "[CONSTRAINT ERROR] Candidate_ID #" << candidate_id << " already exists (PRIMARY KEY).\n";
        return false;
    }
    if (party_id > 0 && !partyIdSet.count(party_id)) {
        cout << "[FK ERROR] Party_ID #" << party_id << " does not exist (use 0 for Independent).\n";
        return false;
    }
    if (!adminIdSet.count(admin_id)) {
        cout << "[FK ERROR] Admin_ID #" << admin_id << " does not exist.\n";
        return false;
    }

    string partySql = (party_id > 0) ? to_string(party_id) : "NULL";
    string manifestoSql = manifesto.empty() ? "NULL" : ("'" + escapeString(manifesto) + "'");

    string query = "INSERT INTO candidate (Candidate_ID, First_Name, Last_Name, Manifesto, Party_ID) VALUES ("
                   + to_string(candidate_id) + ", '" + escapeString(first_name) + "', '"
                   + escapeString(last_name) + "', " + manifestoSql + ", " + partySql + ")";

    if (mysql_query(conn, query.c_str()) == 0) {
        candidateIdSet.insert(candidate_id);
        if (!qualification.empty()) {
            string qualQ = "INSERT INTO candidate_qualification (Candidate_ID, Qualification) VALUES ("
                           + to_string(candidate_id) + ", '" + escapeString(qualification) + "')";
            if (mysql_query(conn, qualQ.c_str()) != 0) {
                cerr << "[DB WARNING - candidate_qualification] " << mysql_error(conn) << "\n";
            }
        }
        recordAuditLog(admin_id, "REGISTER_CANDIDATE_" + to_string(candidate_id), ip_address);
        cout << "[INSERT] Candidate " << first_name << " " << last_name << " (#" << candidate_id << ") registered.\n";
        return true;
    } else {
        cerr << "[DB ERROR - candidate] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::createElection(int election_id, const string& title, const string& election_date,
                                           const string& start_time, const string& end_time, const string& status,
                                           int admin_id, const string& ip_address) {
    if (electionIdSet.count(election_id)) {
        cout << "[CONSTRAINT ERROR] Election_ID #" << election_id << " already exists (PRIMARY KEY).\n";
        return false;
    }
    if (!isValidTimeRange(start_time, end_time)) {
        cout << "[CONSTRAINT ERROR] Invalid time format or End_Time <= Start_Time (CHECK constraint).\n";
        return false;
    }
    if (!isValidElectionStatus(status)) {
        cout << "[CONSTRAINT ERROR] Status must be 'Upcoming', 'Active', or 'Closed'.\n";
        return false;
    }
    if (!adminIdSet.count(admin_id)) {
        cout << "[FK ERROR] Admin_ID #" << admin_id << " does not exist.\n";
        return false;
    }

    string query = "INSERT INTO election (Election_ID, Title, Election_Date, Start_Time, End_Time, Status, Admin_ID) VALUES ("
                   + to_string(election_id) + ", '" + escapeString(title) + "', '"
                   + escapeString(election_date) + "', '" + escapeString(start_time) + "', '"
                   + escapeString(end_time) + "', '" + escapeString(status) + "', "
                   + to_string(admin_id) + ")";

    if (mysql_query(conn, query.c_str()) == 0) {
        electionIdSet.insert(election_id);
        recordAuditLog(admin_id, "CREATE_ELECTION_" + to_string(election_id), ip_address);
        cout << "[INSERT] Election '" << title << "' (#" << election_id << ") created.\n";
        return true;
    } else {
        cerr << "[DB ERROR - election] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::registerVoter(string voter_id, const string& first_name, const string& last_name,
                                          const string& dob, const string& email, const string& constituency,
                                          int admin_id, const string& ip_address) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format. Expected XXXXX-XXXXXXX-X (e.g., 35202-1234567-1).\n";
        return false;
    }
    if (!isAtLeast18(dob)) {
        cout << "[CONSTRAINT ERROR] Voter must be at least 18 years old (valid YYYY-MM-DD format).\n";
        return false;
    }
    if (voterHashTable.count(voter_id)) {
        cout << "[CONSTRAINT ERROR] Voter_ID " << voter_id << " already exists (PRIMARY KEY).\n";
        return false;
    }
    if (!adminIdSet.count(admin_id)) {
        cout << "[FK ERROR] Admin_ID #" << admin_id << " does not exist.\n";
        return false;
    }

    string query = "INSERT INTO voter (Voter_ID, First_Name, Last_Name, DOB, Email, Constituency, Has_Voted, Admin_ID, Verification_Date) VALUES ('"
                   + escapeString(voter_id) + "', '" + escapeString(first_name) + "', '"
                   + escapeString(last_name) + "', '" + escapeString(dob) + "', '"
                   + escapeString(email) + "', '" + escapeString(constituency) + "', 0, "
                   + to_string(admin_id) + ", CURDATE())";

    if (mysql_query(conn, query.c_str()) == 0) {
        voterHashTable[voter_id] = {voter_id, first_name, last_name, dob, email, constituency, false, admin_id, "TODAY"};
        recordAuditLog(admin_id, "REGISTER_VOTER_" + voter_id, ip_address);
        cout << "[INSERT] Voter " << first_name << " " << last_name << " (" << voter_id << ") registered.\n";
        return true;
    } else {
        cerr << "[DB ERROR - voter] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::enrollVoterInElection(string voter_id, int election_id, int admin_id, const string& ip_address) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format. Expected XXXXX-XXXXXXX-X.\n";
        return false;
    }
    if (!voterHashTable.count(voter_id)) {
        cout << "[FK ERROR] Voter_ID " << voter_id << " does not exist in VOTER.\n";
        return false;
    }
    if (!electionIdSet.count(election_id)) {
        cout << "[FK ERROR] Election_ID #" << election_id << " does not exist in ELECTION.\n";
        return false;
    }

    string key = makeCompositeKey(voter_id, election_id);
    if (eligibleParticipantSet.count(key)) {
        cout << "[CONSTRAINT ERROR] Voter " << voter_id << " is already enrolled in Election #" << election_id << ".\n";
        return false;
    }

    string query = "INSERT INTO participates_in (Voter_ID, Election_ID) VALUES ('"
                   + escapeString(voter_id) + "', " + to_string(election_id) + ")";

    if (mysql_query(conn, query.c_str()) == 0) {
        eligibleParticipantSet.insert(key);
        recordAuditLog(admin_id, "ENROLL_VOTER_" + voter_id + "_E" + to_string(election_id), ip_address);
        cout << "[INSERT] Voter " << voter_id << " enrolled in Election #" << election_id << ".\n";
        return true;
    } else {
        cerr << "[DB ERROR - participates_in] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::assignCandidateToElection(int candidate_id, int election_id, int admin_id, const string& ip_address) {
    if (!candidateIdSet.count(candidate_id)) {
        cout << "[FK ERROR] Candidate_ID #" << candidate_id << " does not exist in CANDIDATE.\n";
        return false;
    }
    if (!electionIdSet.count(election_id)) {
        cout << "[FK ERROR] Election_ID #" << election_id << " does not exist in ELECTION.\n";
        return false;
    }

    string key = makeCompositeKey(to_string(candidate_id), election_id);
    if (contestingCandidateSet.count(key)) {
        cout << "[CONSTRAINT ERROR] Candidate #" << candidate_id << " is already contesting in Election #" << election_id << ".\n";
        return false;
    }

    string query = "INSERT INTO contests_in (Candidate_ID, Election_ID, Total_Votes_Received) VALUES ("
                   + to_string(candidate_id) + ", " + to_string(election_id) + ", 0)";

    if (mysql_query(conn, query.c_str()) == 0) {
        contestingCandidateSet.insert(key);
        recordAuditLog(admin_id, "ASSIGN_CANDIDATE_" + to_string(candidate_id) + "_E" + to_string(election_id), ip_address);
        cout << "[INSERT] Candidate #" << candidate_id << " added to Election #" << election_id << ".\n";
        return true;
    } else {
        cerr << "[DB ERROR - contests_in] " << mysql_error(conn) << "\n";
        return false;
    }
}

// ==================== UPDATE & DELETE OPERATIONS ====================

bool OnlineVotingDSManager::updateVoterDetails(string voter_id, const string& new_email, const string& new_constituency,
                                                 int admin_id, const string& ip_address) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format. Expected XXXXX-XXXXXXX-X.\n";
        return false;
    }
    auto it = voterHashTable.find(voter_id);
    if (it == voterHashTable.end()) {
        cout << "[ERROR] Voter_ID " << voter_id << " not found.\n";
        return false;
    }

    string query = "UPDATE voter SET Email = '" + escapeString(new_email) +
                   "', Constituency = '" + escapeString(new_constituency) +
                   "' WHERE Voter_ID = '" + escapeString(voter_id) + "'";

    if (mysql_query(conn, query.c_str()) == 0) {
        it->second.email = new_email;
        it->second.constituency = new_constituency;
        recordAuditLog(admin_id, "UPDATE_VOTER_" + voter_id, ip_address);
        cout << "[UPDATE] Voter " << voter_id << " updated successfully.\n";
        return true;
    } else {
        cerr << "[DB ERROR - update voter] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::updateCandidateDetails(int candidate_id, const string& new_manifesto, int new_party_id,
                                                     int admin_id, const string& ip_address) {
    if (!candidateIdSet.count(candidate_id)) {
        cout << "[ERROR] Candidate_ID #" << candidate_id << " not found.\n";
        return false;
    }
    if (new_party_id > 0 && !partyIdSet.count(new_party_id)) {
        cout << "[FK ERROR] Party_ID #" << new_party_id << " does not exist.\n";
        return false;
    }

    string partySql = (new_party_id > 0) ? to_string(new_party_id) : "NULL";
    string manifestoSql = new_manifesto.empty() ? "NULL" : ("'" + escapeString(new_manifesto) + "'");

    string query = "UPDATE candidate SET Manifesto = " + manifestoSql +
                   ", Party_ID = " + partySql +
                   " WHERE Candidate_ID = " + to_string(candidate_id);

    if (mysql_query(conn, query.c_str()) == 0) {
        recordAuditLog(admin_id, "UPDATE_CANDIDATE_" + to_string(candidate_id), ip_address);
        cout << "[UPDATE] Candidate #" << candidate_id << " updated successfully.\n";
        return true;
    } else {
        cerr << "[DB ERROR - update candidate] " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::removeVoterFromElection(string voter_id, int election_id, int admin_id, const string& ip_address) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format.\n";
        return false;
    }
    string key = makeCompositeKey(voter_id, election_id);
    if (votedHashSet.count(key)) {
        cout << "[DENIED] Voter " << voter_id << " already cast a vote in Election #" << election_id << ".\n";
        return false;
    }

    string query = "DELETE FROM participates_in WHERE Voter_ID = '" + escapeString(voter_id) +
                   "' AND Election_ID = " + to_string(election_id);

    if (mysql_query(conn, query.c_str()) == 0 && mysql_affected_rows(conn) > 0) {
        eligibleParticipantSet.erase(key);
        recordAuditLog(admin_id, "REMOVE_ENROLLMENT_" + voter_id + "_E" + to_string(election_id), ip_address);
        cout << "[DELETE] Voter " << voter_id << " removed from Election #" << election_id << ".\n";
        return true;
    } else {
        cout << "[WARNING] Enrollment record not found or database error: " << mysql_error(conn) << "\n";
        return false;
    }
}

bool OnlineVotingDSManager::deleteVoter(string voter_id, int admin_id, const string& ip_address) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format.\n";
        return false;
    }
    if (!voterHashTable.count(voter_id)) {
        cout << "[ERROR] Voter_ID " << voter_id << " not found.\n";
        return false;
    }

    string query = "DELETE FROM voter WHERE Voter_ID = '" + escapeString(voter_id) + "'";

    if (mysql_query(conn, query.c_str()) == 0) {
        voterHashTable.erase(voter_id);
        for (auto it = eligibleParticipantSet.begin(); it != eligibleParticipantSet.end(); ) {
            if (it->rfind(voter_id + "_", 0) == 0) it = eligibleParticipantSet.erase(it);
            else ++it;
        }
        recordAuditLog(admin_id, "DELETE_VOTER_" + voter_id, ip_address);
        cout << "[DELETE] Voter " << voter_id << " deleted (PARTICIPATES_IN cascaded).\n";
        return true;
    } else {
        cerr << "[FK CONSTRAINT - delete voter] " << mysql_error(conn)
             << " (Voters with records in CASTS_VOTE cannot be deleted: ON DELETE RESTRICT).\n";
        return false;
    }
}

bool OnlineVotingDSManager::deleteCandidate(int candidate_id, int admin_id, const string& ip_address) {
    if (!candidateIdSet.count(candidate_id)) {
        cout << "[ERROR] Candidate_ID #" << candidate_id << " not found.\n";
        return false;
    }

    string query = "DELETE FROM candidate WHERE Candidate_ID = " + to_string(candidate_id);

    if (mysql_query(conn, query.c_str()) == 0) {
        candidateIdSet.erase(candidate_id);
        string prefix = to_string(candidate_id) + "_";
        for (auto it = contestingCandidateSet.begin(); it != contestingCandidateSet.end(); ) {
            if (it->rfind(prefix, 0) == 0) it = contestingCandidateSet.erase(it);
            else ++it;
        }
        recordAuditLog(admin_id, "DELETE_CANDIDATE_" + to_string(candidate_id), ip_address);
        cout << "[DELETE] Candidate #" << candidate_id << " deleted (CONTESTS_IN & QUALIFICATION cascaded).\n";
        return true;
    } else {
        cerr << "[FK CONSTRAINT - delete candidate] " << mysql_error(conn)
             << " (Candidates with records in CASTS_VOTE cannot be deleted: ON DELETE RESTRICT).\n";
        return false;
    }
}

// ==================== DISPLAY / VIEW OPERATIONS ====================

void OnlineVotingDSManager::displayAllVoters() {
    string query = "SELECT Voter_ID, First_Name, Last_Name, DOB, Email, Constituency, Has_Voted, Admin_ID, Verification_Date "
                   "FROM voter ORDER BY First_Name ASC";
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display voters] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n==================== REGISTERED VOTERS ====================\n";
    cout << left << setw(17) << "CNIC / Voter_ID"
         << setw(18) << "Full Name"
         << setw(12) << "DOB"
         << setw(24) << "Email"
         << setw(18) << "Constituency"
         << setw(10) << "Voted?"
         << "Admin#\n";
    cout << string(105, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        string fullName = string(row[1]) + " " + string(row[2]);
        string votedStr = (stoi(row[6]) == 1) ? "Yes" : "No";
        cout << left << setw(17) << row[0]
             << setw(18) << fullName
             << setw(12) << row[3]
             << setw(24) << row[4]
             << setw(18) << row[5]
             << setw(10) << votedStr
             << row[7] << "\n";
        count++;
    }
    cout << string(105, '-') << "\nTotal Voters: " << count << "\n";
    mysql_free_result(res);
}

void OnlineVotingDSManager::displayAllParties() {
    string query = "SELECT Party_ID, Party_Name, Election_Symbol, Headquarters_City, Headquarters_Address "
                   "FROM party ORDER BY Party_ID ASC";
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display parties] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n==================== POLITICAL PARTIES ====================\n";
    cout << left << setw(10) << "Party_ID"
         << setw(26) << "Party Name"
         << setw(18) << "Symbol"
         << setw(15) << "HQ City"
         << "HQ Address\n";
    cout << string(95, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        cout << left << setw(10) << row[0]
             << setw(26) << row[1]
             << setw(18) << row[2]
             << setw(15) << row[3]
             << row[4] << "\n";
        count++;
    }
    cout << string(95, '-') << "\nTotal Parties: " << count << "\n";
    mysql_free_result(res);
}

void OnlineVotingDSManager::displayAllCandidates() {
    string query = "SELECT c.Candidate_ID, CONCAT(c.First_Name, ' ', c.Last_Name) AS Full_Name, "
                   "COALESCE(p.Party_Name, 'Independent') AS Party_Name, "
                   "COALESCE(GROUP_CONCAT(cq.Qualification SEPARATOR ', '), 'N/A') AS Qualifications, "
                   "COALESCE(c.Manifesto, 'No Manifesto') AS Manifesto "
                   "FROM candidate c "
                   "LEFT JOIN party p ON c.Party_ID = p.Party_ID "
                   "LEFT JOIN candidate_qualification cq ON c.Candidate_ID = cq.Candidate_ID "
                   "GROUP BY c.Candidate_ID, c.First_Name, c.Last_Name, p.Party_Name, c.Manifesto "
                   "ORDER BY c.Candidate_ID ASC";
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display candidates] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n==================== REGISTERED CANDIDATES ====================\n";
    cout << left << setw(8) << "ID"
         << setw(18) << "Candidate Name"
         << setw(24) << "Party"
         << setw(25) << "Qualification"
         << "Manifesto\n";
    cout << string(105, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        cout << left << setw(8) << row[0]
             << setw(18) << row[1]
             << setw(24) << row[2]
             << setw(25) << row[3]
             << row[4] << "\n";
        count++;
    }
    cout << string(105, '-') << "\nTotal Candidates: " << count << "\n";
    mysql_free_result(res);
}

void OnlineVotingDSManager::displayAllElections() {
    string query = "SELECT e.Election_ID, e.Title, e.Election_Date, e.Start_Time, e.End_Time, e.Status, a.Username "
                   "FROM election e "
                   "JOIN admin a ON e.Admin_ID = a.Admin_ID "
                   "ORDER BY e.Election_ID ASC";
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display elections] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n==================== ELECTIONS ====================\n";
    cout << left << setw(8) << "ID"
         << setw(34) << "Title"
         << setw(13) << "Date"
         << setw(19) << "Timing"
         << setw(11) << "Status"
         << "Managed By\n";
    cout << string(100, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        string timing = string(row[3]) + "-" + string(row[4]);
        cout << left << setw(8) << row[0]
             << setw(34) << row[1]
             << setw(13) << row[2]
             << setw(19) << timing
             << setw(11) << row[5]
             << row[6] << "\n";
        count++;
    }
    cout << string(100, '-') << "\nTotal Elections: " << count << "\n";
    mysql_free_result(res);
}

void OnlineVotingDSManager::displayElectionEnrollments(int election_id) {
    string query = "SELECT p.Voter_ID, CONCAT(v.First_Name, ' ', v.Last_Name) AS Voter_Name, "
                   "v.Constituency, v.Has_Voted "
                   "FROM participates_in p "
                   "JOIN voter v ON p.Voter_ID = v.Voter_ID "
                   "WHERE p.Election_ID = " + to_string(election_id);
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display enrollments] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n=== Enrolled Voters for Election #" << election_id << " ===\n";
    cout << left << setw(18) << "CNIC / Voter_ID"
         << setw(20) << "Voter Name"
         << setw(20) << "Constituency"
         << "Status\n";
    cout << string(70, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        string status = (stoi(row[3]) == 1) ? "Voted" : "Eligible (Pending)";
        cout << left << setw(18) << row[0]
             << setw(20) << row[1]
             << setw(20) << row[2]
             << status << "\n";
        count++;
    }
    cout << string(70, '-') << "\nTotal Enrolled: " << count << "\n";
    mysql_free_result(res);
}

void OnlineVotingDSManager::displayCastVotes() {
    string query = "SELECT cv.Voter_ID, CONCAT(v.First_Name, ' ', v.Last_Name) AS Voter_Name, "
                   "cv.Candidate_ID, CONCAT(c.First_Name, ' ', c.Last_Name) AS Candidate_Name, "
                   "cv.Vote_Timestamp "
                   "FROM casts_vote cv "
                   "JOIN voter v ON cv.Voter_ID = v.Voter_ID "
                   "JOIN candidate c ON cv.Candidate_ID = c.Candidate_ID "
                   "ORDER BY cv.Vote_Timestamp DESC";
    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - display casts_vote] " << mysql_error(conn) << "\n";
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\n==================== CAST BALLOTS RECORD ====================\n";
    cout << left << setw(18) << "Voter CNIC"
         << setw(18) << "Voter Name"
         << setw(22) << "Voted For (ID & Name)"
         << "Timestamp\n";
    cout << string(82, '-') << "\n";

    int count = 0;
    while ((row = mysql_fetch_row(res))) {
        string candInfo = "#" + string(row[2]) + " " + string(row[3]);
        cout << left << setw(18) << row[0]
             << setw(18) << row[1]
             << setw(22) << candInfo
             << row[4] << "\n";
        count++;
    }
    cout << string(82, '-') << "\nTotal Ballots Cast: " << count << "\n";
    mysql_free_result(res);
}

// ==================== VOTING, LEADERBOARD, STACK & LINKED LIST ====================

void OnlineVotingDSManager::enqueueVoter(string voter_id, int election_id) {
    if (!formatAndValidateCNIC(voter_id)) {
        cout << "[CONSTRAINT ERROR] Invalid CNIC format. Expected XXXXX-XXXXXXX-X.\n";
        return;
    }
    auto it = voterHashTable.find(voter_id);
    if (it == voterHashTable.end()) {
        cout << "[ERROR] Voter_ID " << voter_id << " not found in verified VOTER registry.\n";
        return;
    }

    Voter v = it->second;
    string key = makeCompositeKey(v.voter_id, election_id);

    if (!eligibleParticipantSet.count(key)) {
        cout << "[DENIED] " << v.first_name << " is not enrolled in PARTICIPATES_IN for Election #" << election_id << ".\n";
        return;
    }
    if (votedHashSet.count(key)) {
        cout << "[DENIED] " << v.first_name << " already voted in Election #" << election_id << ".\n";
        return;
    }

    pollingQueue.push({v, election_id});
    cout << "[QUEUE] " << v.first_name << " " << v.last_name
         << " (" << v.voter_id << ") added to polling queue (Size: " << pollingQueue.size() << ").\n";
}

void OnlineVotingDSManager::processNextVote(int candidate_id, int verifying_admin_id, const string& ip_address) {
    if (pollingQueue.empty()) {
        cout << "[QUEUE] Polling queue is empty.\n";
        return;
    }

    Voter v = pollingQueue.front().first;
    int election_id = pollingQueue.front().second;
    pollingQueue.pop();

    if (!contestingCandidateSet.count(makeCompositeKey(to_string(candidate_id), election_id))) {
        cout << "[DENIED] Candidate #" << candidate_id << " is not contesting in Election #" << election_id << ".\n";
        return;
    }

    string queryVote = "INSERT INTO casts_vote (Voter_ID, Candidate_ID) VALUES ('"
                       + escapeString(v.voter_id) + "', " + to_string(candidate_id) + ")";
    if (mysql_query(conn, queryVote.c_str()) != 0) {
        cerr << "[DB ERROR - casts_vote] " << mysql_error(conn) << "\n";
        return;
    }

    string queryTally = "UPDATE contests_in SET Total_Votes_Received = Total_Votes_Received + 1 "
                        "WHERE Candidate_ID = " + to_string(candidate_id) +
                        " AND Election_ID = " + to_string(election_id);
    if (mysql_query(conn, queryTally.c_str()) != 0) {
        cerr << "[DB ERROR - contests_in] " << mysql_error(conn) << "\n";
        return;
    }

    string queryVoter = "UPDATE voter SET Has_Voted = 1 WHERE Voter_ID = '" + escapeString(v.voter_id) + "'";
    mysql_query(conn, queryVoter.c_str());

    voterHashTable[v.voter_id].has_voted = true;
    votedHashSet.insert(makeCompositeKey(v.voter_id, election_id));
    recordAuditLog(verifying_admin_id, "RECORD_VOTE_ELECTION_" + to_string(election_id), ip_address);

    cout << "[SUCCESS] Vote recorded for " << v.first_name << " " << v.last_name
         << " -> Candidate #" << candidate_id << "!\n";
}

void OnlineVotingDSManager::displayLeaderboardMaxHeap(int election_id) {
    string query = "SELECT c.Candidate_ID, CONCAT(c.First_Name, ' ', c.Last_Name) AS Full_Name, "
                   "COALESCE(p.Party_Name, 'Independent') AS Party_Name, ci.Total_Votes_Received "
                   "FROM contests_in ci "
                   "JOIN candidate c ON ci.Candidate_ID = c.Candidate_ID "
                   "LEFT JOIN party p ON c.Party_ID = p.Party_ID "
                   "WHERE ci.Election_ID = " + to_string(election_id);

    if (mysql_query(conn, query.c_str()) != 0) {
        cerr << "[DB ERROR - LEADERBOARD] " << mysql_error(conn) << "\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;
    priority_queue<CandidateScore> maxHeap;

    while ((row = mysql_fetch_row(res))) {
        CandidateScore cs;
        cs.candidate_id = stoi(row[0]);
        cs.name = row[1];
        cs.party = row[2];
        cs.total_votes = stoi(row[3]);
        maxHeap.push(cs);
    }
    mysql_free_result(res);

    cout << "\n=== Live Leaderboard (Max-Heap) for Election #" << election_id << " ===\n";
    int rank = 1;
    while (!maxHeap.empty()) {
        CandidateScore top = maxHeap.top();
        maxHeap.pop();
        cout << "Rank " << rank++ << ": " << top.name << " (" << top.party << ") - "
             << top.total_votes << " votes\n";
    }
}

void OnlineVotingDSManager::updateElectionStatus(int election_id, const string& new_status, int admin_id, const string& ip_address) {
    if (!isValidElectionStatus(new_status)) {
        cout << "[CONSTRAINT ERROR] Status must be 'Upcoming', 'Active', or 'Closed'.\n";
        return;
    }
    string selectQ = "SELECT Status FROM election WHERE Election_ID = " + to_string(election_id);
    if (mysql_query(conn, selectQ.c_str()) != 0) return;

    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    if (!row) {
        cout << "[ERROR] Election #" << election_id << " not found.\n";
        mysql_free_result(res);
        return;
    }
    string old_status = row[0];
    mysql_free_result(res);

    string updateQ = "UPDATE election SET Status = '" + escapeString(new_status) +
                     "' WHERE Election_ID = " + to_string(election_id);

    if (mysql_query(conn, updateQ.c_str()) == 0) {
        adminUndoStack.push({election_id, old_status, new_status, admin_id});
        recordAuditLog(admin_id, "UPDATE_ELECTION_STATUS_" + new_status, ip_address);
        cout << "[ADMIN] Election #" << election_id << " status updated: '" << old_status
             << "' -> '" << new_status << "' (Pushed to Undo Stack).\n";
    } else {
        cerr << "[DB ERROR - election] " << mysql_error(conn) << "\n";
    }
}

void OnlineVotingDSManager::undoLastAdminAction(const string& ip_address) {
    if (adminUndoStack.empty()) {
        cout << "[STACK] Nothing to undo.\n";
        return;
    }

    AdminUndoAction act = adminUndoStack.top();
    adminUndoStack.pop();

    string revertQ = "UPDATE election SET Status = '" + escapeString(act.previous_status) +
                     "' WHERE Election_ID = " + to_string(act.election_id);

    if (mysql_query(conn, revertQ.c_str()) == 0) {
        recordAuditLog(act.admin_id, "UNDO_ELECTION_STATUS_" + act.previous_status, ip_address);
        cout << "[UNDO] Reverted Election #" << act.election_id
             << " back to '" << act.previous_status << "'.\n";
    }
}

void OnlineVotingDSManager::showAuditLogs(int limit) {
    auditList.display(limit);
}