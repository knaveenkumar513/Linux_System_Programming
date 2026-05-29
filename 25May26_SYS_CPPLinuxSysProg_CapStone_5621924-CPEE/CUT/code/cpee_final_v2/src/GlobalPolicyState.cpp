#include "../inc/GlobalPolicyState.h"

GlobalPolicyState::GlobalPolicyState() : globalBlock(true) {}

bool GlobalPolicyState::handleRequest(int /*senderId*/) {
    // CPEE_FR_07: immediate blockade — no delay, no exceptions
    return false; // BLOCK ALL
}

std::string GlobalPolicyState::getPolicyType() const {
    return "GLOBAL_POLICY";
}
