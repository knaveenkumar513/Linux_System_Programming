#include "../inc/Authenticator.h"

Authenticator::Authenticator(RegistryManager& reg) : registry(reg) {}

// ── enrolNode ─────────────────────────────────────────────────────────────────
bool Authenticator::enrolNode(int nodeId, const std::string& password) {
    return registry.registerNewNode(nodeId, password);
}

// ── authenticate ─────────────────────────────────────────────────────────────
// Returns "OK" / "NOT_FOUND" / "WRONG_PASSWORD"
std::string Authenticator::authenticate(int nodeId, const std::string& password) const {
    return registry.authenticateNode(nodeId, password);
}

// ── authorize ─────────────────────────────────────────────────────────────────
// Id-only check used internally by CentralController for policy lookups.
bool Authenticator::authorize(int clientId) const {
    return registry.isClientRegistered(clientId);
}
