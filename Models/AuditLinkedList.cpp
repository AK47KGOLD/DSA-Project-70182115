#include "Models.h"
#include <iostream>

using namespace std;

AuditNode::AuditNode(int aid, int seq, string act, string ts, string ip)
    : admin_id(aid), log_seq_no(seq), action_type(act), timestamp(ts), ip_address(ip), next(nullptr) {}

AuditLinkedList::AuditLinkedList() : head(nullptr), tail(nullptr) {}

AuditLinkedList::~AuditLinkedList() {
    AuditNode* curr = head;
    while (curr) {
        AuditNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

void AuditLinkedList::append(int aid, int seq, string act, string ts, string ip) {
    AuditNode* newNode = new AuditNode(aid, seq, act, ts, ip);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void AuditLinkedList::display(int limit) {
    AuditNode* curr = head;
    int count = 0;
    cout << "\n--- In-Memory Audit Log (Singly Linked List) ---\n";
    while (curr && count < limit) {
        cout << "[" << curr->timestamp << "] Admin #" << curr->admin_id
             << " (Seq #" << curr->log_seq_no << ") -> " << curr->action_type
             << " | IP: " << curr->ip_address << "\n";
        curr = curr->next;
        count++;
    }
}