#ifndef VOTING_MANAGER_H
#define VOTING_MANAGER_H

#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <mysql.h>
#include "../Models/Models.h"

class OnlineVotingDSManager {
private:
    MYSQL* conn;

    // In-Memory Data Structures synchronized with MySQL 8.0
    std::unordered_map<std::string, Voter> voterHashTable;       // PK: Voter_ID (CNIC)
    std::unordered_set<int> adminIdSet;                          // PK: Admin_ID
    std::unordered_set<int> partyIdSet;                          // PK: Party_ID
    std::unordered_set<int> candidateIdSet;                      // PK: Candidate_ID
    std::unordered_set<int> electionIdSet;                       // PK: Election_ID
    std::unordered_set<std::string> eligibleParticipantSet;      // Composite PK: Voter_ID + "_" + Election_ID
    std::unordered_set<std::string> contestingCandidateSet;      // Composite PK: Candidate_ID + "_" + Election_ID
    std::unordered_set<std::string> votedHashSet;                // Composite: Voter_ID + "_" + Election_ID
    std::queue<std::pair<Voter, int>> pollingQueue;              // FIFO Queue: {Voter, Election_ID}
    AuditLinkedList auditList;                                   // Weak Entity: AUDIT_LOG
    std::stack<AdminUndoAction> adminUndoStack;                  // LIFO Stack: ELECTION.Status rollback

    std::string makeCompositeKey(const std::string& id1, int id2);
    std::string escapeString(const std::string& input);
    int getNextLogSequence(int admin_id);
    void recordAuditLog(int admin_id, const std::string& action_type, const std::string& ip_address);

public:
    OnlineVotingDSManager(const char* host, const char* user, const char* pass, const char* db, unsigned int port = 3306);
    ~OnlineVotingDSManager();

    void loadFromDatabase();

    // Insert Operations
    bool addAdmin(int new_admin_id, const std::string& username, const std::string& role,
                  const std::string& contact_number, int acting_admin_id, const std::string& ip_address = "10.0.0.1");
    bool addParty(int party_id, const std::string& party_name, const std::string& symbol,
                  const std::string& hq_city, const std::string& hq_address,
                  int admin_id, const std::string& ip_address = "10.0.0.1");
    bool registerCandidate(int candidate_id, const std::string& first_name, const std::string& last_name,
                           const std::string& manifesto, int party_id, const std::string& qualification,
                           int admin_id, const std::string& ip_address = "10.0.0.1");
    bool createElection(int election_id, const std::string& title, const std::string& election_date,
                        const std::string& start_time, const std::string& end_time, const std::string& status,
                        int admin_id, const std::string& ip_address = "10.0.0.1");
    bool registerVoter(std::string voter_id, const std::string& first_name, const std::string& last_name,
                       const std::string& dob, const std::string& email, const std::string& constituency,
                       int admin_id, const std::string& ip_address = "10.0.0.1");
    bool enrollVoterInElection(std::string voter_id, int election_id, int admin_id,
                               const std::string& ip_address = "10.0.0.1");
    bool assignCandidateToElection(int candidate_id, int election_id, int admin_id,
                                   const std::string& ip_address = "10.0.0.1");

    // Update & Delete Operations
    bool updateVoterDetails(std::string voter_id, const std::string& new_email, const std::string& new_constituency,
                            int admin_id, const std::string& ip_address = "10.0.0.1");
    bool updateCandidateDetails(int candidate_id, const std::string& new_manifesto, int new_party_id,
                                int admin_id, const std::string& ip_address = "10.0.0.1");
    bool removeVoterFromElection(std::string voter_id, int election_id, int admin_id,
                                 const std::string& ip_address = "10.0.0.1");
    bool deleteVoter(std::string voter_id, int admin_id, const std::string& ip_address = "10.0.0.1");
    bool deleteCandidate(int candidate_id, int admin_id, const std::string& ip_address = "10.0.0.1");

    // Display Operations
    void displayAllVoters();
    void displayAllParties();
    void displayAllCandidates();
    void displayAllElections();
    void displayElectionEnrollments(int election_id);
    void displayCastVotes();

    // Voting, Leaderboard, Stack & Linked List Operations
    void enqueueVoter(std::string voter_id, int election_id);
    void processNextVote(int candidate_id, int verifying_admin_id = 2, const std::string& ip_address = "10.0.0.99");
    void displayLeaderboardMaxHeap(int election_id);
    void updateElectionStatus(int election_id, const std::string& new_status, int admin_id, const std::string& ip_address = "10.0.0.1");
    void undoLastAdminAction(const std::string& ip_address = "10.0.0.1");
    void showAuditLogs(int limit = 10);
};

#endif // VOTING_MANAGER_H