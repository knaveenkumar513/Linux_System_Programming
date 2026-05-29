#ifndef POLICY_STATE_H
#define POLICY_STATE_H

// Abstract base class — State Design Pattern (HLD 3.2.3)
// CPEE_FR_01 : defines interface for Comprehensive + Granular policies
// CPEE_FR_07 : handleRequest() returns result immediately — no delay

#include <string>

class PolicyState {
public:
    // Returns true = ALLOW, false = BLOCK
    virtual bool        handleRequest(int senderId) = 0;

    // Returns "GLOBAL_POLICY" or "SELECTIVE_POLICY"
    virtual std::string getPolicyType() const = 0;

    virtual ~PolicyState() = default;
};

#endif // POLICY_STATE_H
