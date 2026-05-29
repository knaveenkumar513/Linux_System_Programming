#ifndef CENTRAL_CONTROLLER_H
#define CENTRAL_CONTROLLER_H

// CentralController — Singleton (HLD 3.2.3)
//
// CPEE_FR_02 : single policy per node
// CPEE_FR_03 : real-time registry (dynamically populated)
// CPEE_FR_04 : retract-then-deploy enforced
// CPEE_FR_05 : thread-safe with mutex
// CPEE_FR_06 : inbound session lookup
// CPEE_FR_07 : immediate signal rejection
// CPEE_FR_08 : redundant policy prevention (same-type check with distinct error)
//
// FIX: POLICY_FILE path now resolved at runtime via resolveDataDir()
//      so policies.dat always lands in <project>/data/ regardless of CWD.

#include <map>
#include <mutex>
#include <string>
#include <vector>
#include "common.h"
#include "PolicyState.h"
#include "GlobalPolicyState.h"
#include "SelectivePolicyState.h"
#include "Authenticator.h"
#include "RegistryManager.h"
#include "Logger.h"

class CentralController {
public:
    static CentralController* getInstance();

    // Phase 1: First-time Registration
    std::string enrollClient(int nodeId, const std::string& password);

    // Phase 2: Authentication
    std::string authenticateClient(int nodeId, const std::string& password);

    // Policy operations
    std::string deployPolicy(int nodeId,
                             const std::string& policyType,
                             const std::vector<int>& blockedIds = {});

    std::string removePolicy(int nodeId);

    // Inbound session request
    std::string processRequest(int senderId, int targetId);

    // Node-to-node message with policy check
    std::string sendMessage(int senderId, int targetId, const std::string& message);

    // Node lifecycle
    void disconnectClient(int nodeId);
    void registerSocket(int nodeId, int sockfd);
    void unregisterSocket(int nodeId);

    // Query online nodes
    std::vector<int> getOnlineNodes() const;

    CentralController(const CentralController&)            = delete;
    CentralController& operator=(const CentralController&) = delete;
    ~CentralController();

private:
    CentralController();

    static CentralController* instance;
    static std::mutex          classMtx;

    std::map<int, ConnectionState>  activeClients;
    std::map<int, PolicyState*>     policies;
    std::map<int, int>              nodeSockets;
    std::mutex                      dataMtx;

    RegistryManager  registry;
    Authenticator    authenticator;
    Logger*          logger;

    // Resolved at construction time — absolute path to policies.dat
    std::string policyFilePath;

    static std::string resolveDataDir();

    void savePolicies() const;
    void loadPolicies();
};

#endif // CENTRAL_CONTROLLER_H
