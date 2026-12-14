#include "Validators.h"
#include <cctype>
#include <ctime>

using namespace std;

bool formatAndValidateCNIC(string& cnic) {
    string digits;
    for (size_t i = 0; i < cnic.length(); ++i) {
        if (isdigit(static_cast<unsigned char>(cnic[i]))) {
            digits += cnic[i];
        } else if (cnic[i] == '-' && (i == 5 || i == 13)) {
            continue;
        } else {
            return false;
        }
    }
    if (digits.length() != 13) return false;
    cnic = digits.substr(0, 5) + "-" + digits.substr(5, 7) + "-" + digits.substr(12, 1);
    return true;
}

bool isAtLeast18(const string& dob) {
    if (dob.length() != 10 || dob[4] != '-' || dob[7] != '-') return false;

    int birthYear, birthMonth, birthDay;
    try {
        birthYear = stoi(dob.substr(0, 4));
        birthMonth = stoi(dob.substr(5, 2));
        birthDay = stoi(dob.substr(8, 2));
    } catch (...) {
        return false;
    }

    if (birthYear < 1900 || birthMonth < 1 || birthMonth > 12 || birthDay < 1 || birthDay > 31) {
        return false;
    }

    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    int currYear = localTime->tm_year + 1900;
    int currMonth = localTime->tm_mon + 1;
    int currDay = localTime->tm_mday;

    int age = currYear - birthYear;
    if (currMonth < birthMonth || (currMonth == birthMonth && currDay < birthDay)) {
        age--; // Birthday has not occurred yet this year
    }

    return age >= 18;
}

bool isValidAdminRole(const string& role) {
    return role == "Super Admin" || role == "Election Officer" || role == "Auditor";
}

bool isValidElectionStatus(const string& status) {
    return status == "Upcoming" || status == "Active" || status == "Closed";
}

bool isValidTimeRange(const string& start_time, const string& end_time) {
    if (start_time.length() != 8 || end_time.length() != 8) return false;
    if (start_time[2] != ':' || start_time[5] != ':' || end_time[2] != ':' || end_time[5] != ':') return false;
    return end_time > start_time;
}