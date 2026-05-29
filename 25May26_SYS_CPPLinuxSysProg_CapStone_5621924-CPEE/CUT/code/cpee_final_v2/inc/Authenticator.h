#ifndef AUTHENTICATOR_H
#define AUTHENTICATOR_H

// Authenticator — two distinct operations:
//   1. enrolNode(id, password)      → first-time registration
//   2. authenticate(id, password)   → verifies existing node + password
//
// SRS REQ-1 : only nodes in authorized registry are accepted
// SRS REQ-2 : invalid/unsupported requests are rejected

#include "RegistryManager.h"
#include <string>

class Authenticator {
public:
    explicit Authenticator(RegistryManager& registry);

    // First-time enrolment: adds the node + password to the registry.
    // Returns true  → enrolled successfully
    // Returns false → already enrolled (duplicate)
    bool enrolNode(int nodeId, const std::string& password);

    // Subsequent-connect authentication: checks id AND password.
    // Returns "OK" / "NOT_FOUND" / "WRONG_PASSWORD"
    std::string authenticate(int nodeId, const std::string& password) const;

    // Id-only check (for policy lookups — no password needed)
    bool authorize(int clientId) const;

private:
    RegistryManager& registry;
};

#endif // AUTHENTICATOR_H
