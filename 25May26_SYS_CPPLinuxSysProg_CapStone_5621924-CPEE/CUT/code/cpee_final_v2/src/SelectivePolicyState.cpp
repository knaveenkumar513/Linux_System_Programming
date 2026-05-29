#include "../inc/SelectivePolicyState.h"
#include <algorithm>

SelectivePolicyState::SelectivePolicyState() {}

void SelectivePolicyState::addBlockedId(int id) {
    blockedIds.push_back(id);
}

void SelectivePolicyState::removeBlockedId(int id) {
    blockedIds.erase(
        std::remove(blockedIds.begin(), blockedIds.end(), id),
        blockedIds.end()
    );
}

bool SelectivePolicyState::handleRequest(int senderId) {
    // CPEE_FR_07: immediate check — block if in list, allow otherwise
    auto it = std::find(blockedIds.begin(), blockedIds.end(), senderId);
    return (it == blockedIds.end()); // true = ALLOW, false = BLOCK
}

std::string SelectivePolicyState::getPolicyType() const {
    return "SELECTIVE_POLICY";
}

std::vector<int> SelectivePolicyState::getBlockedIds() const {
    return blockedIds;
}
