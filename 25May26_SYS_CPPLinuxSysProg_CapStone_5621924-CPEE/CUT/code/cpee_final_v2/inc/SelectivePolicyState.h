#ifndef SELECTIVE_POLICY_STATE_H
#define SELECTIVE_POLICY_STATE_H

// CPEE_FR_01 — Granular Filtering (selective ID blocking)
// CPEE_FR_07 — Immediate rejection for matched caller IDs

#include "PolicyState.h"
#include <vector>
#include <string>

class SelectivePolicyState : public PolicyState {
public:
    SelectivePolicyState();

    void addBlockedId(int id);
    void removeBlockedId(int id);

    // Returns false (BLOCK) if senderId is in blockedIds, true (ALLOW) otherwise
    bool        handleRequest(int senderId) override;
    std::string getPolicyType() const override;

    std::vector<int> getBlockedIds() const;

private:
    std::vector<int> blockedIds;
};

#endif // SELECTIVE_POLICY_STATE_H
