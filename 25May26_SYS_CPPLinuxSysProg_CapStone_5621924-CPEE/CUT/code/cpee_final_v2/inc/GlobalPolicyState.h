#ifndef GLOBAL_POLICY_STATE_H
#define GLOBAL_POLICY_STATE_H

// CPEE_FR_01 — Comprehensive Interdiction (full signal blockade)
// CPEE_FR_07 — Immediate rejection of ALL inbound session requests

#include "PolicyState.h"

class GlobalPolicyState : public PolicyState {
public:
    GlobalPolicyState();

    // Always returns false — blocks every inbound request immediately
    bool        handleRequest(int senderId) override;
    std::string getPolicyType() const override;

private:
    bool globalBlock;   // always true
};

#endif // GLOBAL_POLICY_STATE_H
