#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Voter {
    std::string voter_id;
    std::string first_name;
    std::string last_name;
    std::string dob;
    std::string email;
    std::string constituency;
    bool has_voted;
    int admin_id;
    std::string verification_date;
};

struct CandidateScore {
    int candidate_id;
    std::string name;
    std::string party;
    int total_votes;

    bool operator<(const CandidateScore& other) const {
        return total_votes < other.total_votes;
    }
};

struct AdminUndoAction {
    int election_id;
    std::string previous_status;
    std::string new_status;
    int admin_id;
};

struct AuditNode {
    int admin_id;
    int log_seq_no;
    std::string action_type;
    std::string timestamp;
    std::string ip_address;
    AuditNode* next;

    AuditNode(int aid, int seq, std::string act, std::string ts, std::string ip);
};

class AuditLinkedList {
private:
    AuditNode* head;
    AuditNode* tail;

public:
    AuditLinkedList();
    ~AuditLinkedList();

    void append(int aid, int seq, std::string act, std::string ts, std::string ip);
    void display(int limit = 10);
};

#endif // MODELS_H