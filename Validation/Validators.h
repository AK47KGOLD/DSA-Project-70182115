#ifndef VALIDATORS_H
#define VALIDATORS_H

#include <string>

bool formatAndValidateCNIC(std::string& cnic);
bool isAtLeast18(const std::string& dob);
bool isValidAdminRole(const std::string& role);
bool isValidElectionStatus(const std::string& status);
bool isValidTimeRange(const std::string& start_time, const std::string& end_time);

#endif // VALIDATORS_H