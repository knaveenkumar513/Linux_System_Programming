#include "../inc/CentralController.h"
#include <sstream>
#include <fstream>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
#include <climits>
#include <libgen.h>
#include <cstring>

// Static member definitions
CentralController* CentralController::instance = nullptr;
std::mutex         CentralController::classMtx;

// ── resolveDataDir ─────────────────────────────────────────────────────────────
// Returns absolute path to <project>/data/ using /proc/self/exe.
// Identical to the same helper in Logger and RegistryManager.
std::string CentralController::resolveDataDir() {
    char exePath[PATH_MAX] = {};
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    if (len <= 0)
        return "../data";   // fallback to relative

    exePath[len] = '\0';
    char pathCopy[PATH_MAX];
    strncpy(pathCopy, exePath, sizeof(pathCopy) - 1);
    std::string binDir = dirname(pathCopy);
    return binDir + "/../data";
}

// ── Constructor / Destructor ───────────────────────────────────────────────────
CentralController::CentralController()
    : authenticator(registry),
      logger(Logger::getInstance())
{
    // Resolve absolute policy file path once at startup
    std::string dataDir = resolveDataDir();
    mkdir(dataDir.c_str(), 0755);
    policyFilePath = dataDir + "/policies.dat";

    // Log persistent registry state
    auto loaded = registry.getClientDetails();
    if (!loaded.empty()) {
        std::string ids;
        for (int id : loaded) ids += std::to_string(id) + " ";
        logger->info("CentralController",
            "Persistent registry loaded. Previously registered nodes: [" + ids + "]");
    } else {
        logger->info("CentralController",
            "No persistent registry found. Starting with empty node registry.");
    }

    loadPolicies();
}

CentralController::~CentralController() {
    for (auto& p : policies)
        delete p.second;
}

// ── Singleton ──────────────────────────────────────────────────────────────────
CentralController* CentralController::getInstance() {
    std::lock_guard<std::mutex> lock(classMtx);
    if (!instance)
        instance = new CentralController();
    return instance;
}

// ── enrollClient ───────────────────────────────────────────────────────────────
// CMD_REGISTER — First-time node enrolment.
// CPEE_FR_03: registry updated immediately on enrolment.

std::string CentralController::enrollClient(int nodeId, const std::string& password) {
    logger->info("Authenticator",
        "REGISTER request received for Node " + std::to_string(nodeId));

    if (password.empty()) {
        logger->warn("Authenticator",
            "E_REGISTER_FAIL: Empty password not allowed for Node " +
            std::to_string(nodeId) + ".");
        return std::string(ERR_UNAUTHORIZED);
    }

    bool enrolled = authenticator.enrolNode(nodeId, password);

    if (!enrolled) {
        logger->warn("Authenticator",
            "E_ALREADY_REGISTERED: Node " + std::to_string(nodeId) +
            " is already enrolled in the registry.");
        return std::string(ERR_ALREADY_REGISTERED);
    }

    {
        std::lock_guard<std::mutex> lock(dataMtx);
        activeClients[nodeId] = ConnectionState::CONNECTED;
    }

    logger->info("Authenticator",
        "Node " + std::to_string(nodeId) + " enrolled successfully. State -> CONNECTED");
    logger->info("RegistryManager",
        "Registry updated: Node " + std::to_string(nodeId) + " added to authorized list.");
    logger->info("Logger",
        "NODE_REGISTERED | Node " + std::to_string(nodeId));

    return std::string(ACK_REGISTER_OK);
}

// ── authenticateClient ─────────────────────────────────────────────────────────
// CMD_AUTHENTICATE — Subsequent connect for already-enrolled nodes.
// SRS REQ-1: only registry nodes accepted.

std::string CentralController::authenticateClient(int nodeId, const std::string& password) {
    logger->info("Authenticator",
        "AUTHENTICATE request received for Node " + std::to_string(nodeId));
    logger->debug("Authenticator",
        "Checking registry + password for Node " + std::to_string(nodeId) + "...");

    std::string result = authenticator.authenticate(nodeId, password);

    if (result == "NOT_FOUND") {
        logger->fatal("Authenticator",
            "E_UNAUTHORIZED: Node " + std::to_string(nodeId) +
            " not found in registry. Connection rejected.");
        return std::string(ERR_UNAUTHORIZED);
    }

    if (result == "WRONG_PASSWORD") {
        logger->warn("Authenticator",
            "E_WRONG_PASSWORD: Node " + std::to_string(nodeId) +
            " — incorrect password. Connection rejected.");
        return std::string(ERR_WRONG_PASSWORD);
    }

    {
        std::lock_guard<std::mutex> lock(dataMtx);
        activeClients[nodeId] = ConnectionState::CONNECTED;
    }

    logger->info("Authenticator",
        "Node " + std::to_string(nodeId) +
        " found in registry. Status: AUTHORIZED -> CONNECTED");
    logger->info("Logger",
        "NODE_AUTHENTICATED | Node " + std::to_string(nodeId));

    return std::string(ACK_AUTH_OK);
}

// ── deployPolicy ───────────────────────────────────────────────────────────────
// CPEE_FR_01, FR_02, FR_08
//
// FR_08 FIX: distinguish same-type redundant deployment (FR_08) from
//            any-type "a policy already exists" (FR_02).
//   - Same type already active  → ERR_POLICY_SAME_TYPE  (FR_08 specific)
//   - Different type active     → ERR_POLICY_ACTIVE     (retract first, FR_02/FR_04)

std::string CentralController::deployPolicy(int nodeId,
                                            const std::string& policyType,
                                            const std::vector<int>& blockedIds) {
    std::lock_guard<std::mutex> lock(dataMtx);

    // Check if any policy is already active for this node
    if (policies.count(nodeId) && policies[nodeId] != nullptr) {
        std::string activeType = policies[nodeId]->getPolicyType();

        // CPEE_FR_08: Redundant deployment — same policy type requested again
        if ((policyType == "GLOBAL"    && activeType == "GLOBAL_POLICY") ||
            (policyType == "SELECTIVE" && activeType == "SELECTIVE_POLICY")) {
            logger->warn("CentralController",
                "E_POLICY_ALREADY_ACTIVE (FR_08): Node " + std::to_string(nodeId) +
                " already has " + activeType +
                " active. Cannot redeploy the same policy type.");
            return std::string(ERR_POLICY_ACTIVE);  // same-type redundant deploy
        }

        // CPEE_FR_02 / FR_04: Different policy active — must retract first
        logger->warn("CentralController",
            "E_RETRACT_REQUIRED (FR_04): Node " + std::to_string(nodeId) +
            " has " + activeType +
            " active. Retract current policy before deploying a different one.");
        return std::string(ERR_RETRACT_REQUIRED);
    }

    if (policyType == "GLOBAL") {
        // CPEE_FR_01 — Comprehensive Interdiction
        policies[nodeId] = new GlobalPolicyState();
        logger->info("CentralController",
            "Request from Node " + std::to_string(nodeId) + ": DEPLOY_GLOBAL_POLICY");
        logger->info("CentralController",
            "[PolicyManager] GlobalPolicyState instantiated for Node " +
            std::to_string(nodeId));
        logger->info("RegistryManager",
            "Node " + std::to_string(nodeId) + " policy -> GLOBAL_POLICY ACTIVE");
        logger->info("Logger",
            "POLICY_DEPLOYED | Node " + std::to_string(nodeId) + " | GLOBAL");
        savePolicies();
        return std::string(ACK_POLICY_DEPLOYED) + "|GLOBAL";

    } else if (policyType == "SELECTIVE") {
        // CPEE_FR_01 — Granular Filtering
        auto* sp = new SelectivePolicyState();
        std::string ids;
        for (int bid : blockedIds) {
            sp->addBlockedId(bid);
            ids += std::to_string(bid) + ",";
        }
        if (!ids.empty()) ids.pop_back();
        policies[nodeId] = sp;
        logger->info("CentralController",
            "Request from Node " + std::to_string(nodeId) +
            ": DEPLOY_SELECTIVE_POLICY | Blocked IDs: [" + ids + "]");
        logger->info("CentralController",
            "[PolicyManager] SelectivePolicyState created for Node " +
            std::to_string(nodeId));
        logger->info("RegistryManager",
            "Node " + std::to_string(nodeId) + " -> SELECTIVE_POLICY ACTIVE");
        logger->info("Logger",
            "POLICY_DEPLOYED | Node " + std::to_string(nodeId) +
            " | SELECTIVE | IDs:[" + ids + "]");
        savePolicies();
        return std::string(ACK_POLICY_DEPLOYED) + "|SELECTIVE|" + ids;

    } else {
        // CPEE_FR_01 / SRS REQ-2: reject unknown policy type
        logger->warn("CentralController",
            "E_INVALID_POLICY_TYPE: Unsupported policy '" + policyType +
            "' from Node " + std::to_string(nodeId) + ". Request rejected.");
        return std::string(ERR_INVALID_POLICY);
    }
}

// ── removePolicy ───────────────────────────────────────────────────────────────
// CPEE_FR_04 — Retract-then-Deploy workflow enforcement

std::string CentralController::removePolicy(int nodeId) {
    std::lock_guard<std::mutex> lock(dataMtx);

    if (!policies.count(nodeId) || policies[nodeId] == nullptr) {
        logger->warn("PolicyManager",
            "E_NO_ACTIVE_POLICY: Node " + std::to_string(nodeId) +
            " has no policy to retract.");
        return std::string(ERR_NO_ACTIVE_POLICY);
    }

    std::string retractedType = policies[nodeId]->getPolicyType();
    delete policies[nodeId];
    policies[nodeId] = nullptr;
    policies.erase(nodeId);

    logger->info("CentralController",
        "Policy (" + retractedType + ") retracted for Node " +
        std::to_string(nodeId) +
        ". Registry updated: Node " + std::to_string(nodeId) + " -> IDLE");
    logger->info("Logger",
        "POLICY_RETRACTED | Node " + std::to_string(nodeId) +
        " | was:" + retractedType);
    savePolicies();
    return std::string(ACK_POLICY_RETRACTED);
}

// ── processRequest ─────────────────────────────────────────────────────────────
// CPEE_FR_06, FR_07

std::string CentralController::processRequest(int senderId, int targetId) {
    PolicyState* pol = nullptr;
    {
        std::lock_guard<std::mutex> lock(dataMtx);
        if (policies.count(targetId))
            pol = policies[targetId];
    }

    logger->info("CentralController",
        "Inbound request: Node " + std::to_string(senderId) +
        " -> Node " + std::to_string(targetId));

    // Check target is registered
    if (!authenticator.authorize(targetId)) {
        logger->warn("CentralController",
            "REQUEST: Target Node " + std::to_string(targetId) +
            " is NOT registered in the registry. Request rejected.");
        logger->info("Logger",
            "BLOCKED | " + std::to_string(senderId) +
            "->" + std::to_string(targetId) +
            " | TARGET_NOT_REGISTERED");
        return std::string(ACK_BLOCKED) + "|TARGET_NOT_REGISTERED";
    }

    // Check target is currently connected
    {
        std::lock_guard<std::mutex> lock(dataMtx);
        if (!nodeSockets.count(targetId)) {
            logger->warn("CentralController",
                "REQUEST: Target Node " + std::to_string(targetId) +
                " is registered but NOT currently connected. Request rejected.");
            logger->info("Logger",
                "BLOCKED | " + std::to_string(senderId) +
                "->" + std::to_string(targetId) +
                " | TARGET_OFFLINE");
            return std::string(ACK_BLOCKED) + "|TARGET_OFFLINE";
        }
    }

    if (!pol) {
        logger->info("PolicyManager",
            "No policy active for Node " + std::to_string(targetId) +
            ". Connection permitted.");
        logger->info("Logger",
            "ALLOWED | " + std::to_string(senderId) + "->" +
            std::to_string(targetId) + " | NO_POLICY");
        return std::string(ACK_ALLOWED) + "|NO_POLICY";
    }

    logger->info("PolicyManager",
        "Lookup: Node " + std::to_string(targetId) +
        " = " + pol->getPolicyType() + " ACTIVE");

    // CPEE_FR_07: immediate evaluation
    bool allowed = pol->handleRequest(senderId);

    if (allowed) {
        logger->info("PolicyManager",
            "Caller " + std::to_string(senderId) +
            " not in blocked list. Connection permitted.");
        logger->info("Logger",
            "ALLOWED | " + std::to_string(senderId) + "->" +
            std::to_string(targetId) + " | " + pol->getPolicyType());
        return std::string(ACK_ALLOWED) + "|" + pol->getPolicyType();
    } else {
        logger->warn("PolicyManager",
            "Signal interdicted immediately. Rejecting request from Node " +
            std::to_string(senderId) + ".");
        logger->info("Logger",
            "BLOCKED | " + std::to_string(senderId) + "->" +
            std::to_string(targetId) + " | " + pol->getPolicyType());
        return std::string(ACK_BLOCKED) + "|" + pol->getPolicyType();
    }
}

// ── disconnectClient ───────────────────────────────────────────────────────────
// SRS REQ-3 / E_NODE_DISCONNECTED

void CentralController::disconnectClient(int nodeId) {
    std::lock_guard<std::mutex> lock(dataMtx);
    if (policies.count(nodeId) && policies[nodeId]) {
        delete policies[nodeId];
        policies[nodeId] = nullptr;
        policies.erase(nodeId);
        savePolicies();
    }
    activeClients.erase(nodeId);
    logger->warn("CentralController",
        "E_NODE_DISCONNECTED: Node " + std::to_string(nodeId) +
        " disconnected. Registry updated. Active policy cleared. Resources released.");
    logger->info("Logger",
        "NODE_DISCONNECTED | Node " + std::to_string(nodeId));
}

// ── registerSocket / unregisterSocket ─────────────────────────────────────────

void CentralController::registerSocket(int nodeId, int sockfd) {
    std::lock_guard<std::mutex> lock(dataMtx);
    nodeSockets[nodeId] = sockfd;
    logger->debug("CentralController",
        "Socket fd=" + std::to_string(sockfd) +
        " registered for Node " + std::to_string(nodeId));
}

void CentralController::unregisterSocket(int nodeId) {
    std::lock_guard<std::mutex> lock(dataMtx);
    nodeSockets.erase(nodeId);
    logger->debug("CentralController",
        "Socket unregistered for Node " + std::to_string(nodeId));
}

// ── sendMessage ────────────────────────────────────────────────────────────────
// CPEE_FR_06/07: policy checked on target before delivery.

std::string CentralController::sendMessage(int senderId,
                                           int targetId,
                                           const std::string& message) {
    logger->info("CentralController",
        "MSG: Node " + std::to_string(senderId) +
        " -> Node " + std::to_string(targetId) +
        " | \"" + message + "\"");

    if (!authenticator.authorize(targetId)) {
        logger->warn("CentralController",
            "MSG: Target Node " + std::to_string(targetId) +
            " is NOT registered. Message rejected.");
        logger->info("Logger",
            "MSG_BLOCKED | " + std::to_string(senderId) +
            "->" + std::to_string(targetId) +
            " | TARGET_NOT_REGISTERED");
        return std::string(ACK_MSG_BLOCKED) + "|TARGET_NOT_REGISTERED";
    }

    PolicyState* pol = nullptr;
    int          targetSock = -1;
    {
        std::lock_guard<std::mutex> lock(dataMtx);
        if (policies.count(targetId))
            pol = policies[targetId];
        if (nodeSockets.count(targetId))
            targetSock = nodeSockets[targetId];
    }

    if (pol) {
        logger->info("PolicyManager",
            "MSG lookup: Node " + std::to_string(targetId) +
            " = " + pol->getPolicyType() + " ACTIVE");

        bool allowed = pol->handleRequest(senderId);
        if (!allowed) {
            logger->warn("PolicyManager",
                "MSG from Node " + std::to_string(senderId) +
                " to Node " + std::to_string(targetId) +
                " BLOCKED by " + pol->getPolicyType());
            logger->info("Logger",
                "MSG_BLOCKED | " + std::to_string(senderId) +
                "->" + std::to_string(targetId) +
                " | " + pol->getPolicyType());
            return std::string(ACK_MSG_BLOCKED) + "|" + pol->getPolicyType();
        }
    }

    if (targetSock < 0) {
        logger->warn("CentralController",
            "MSG: Target Node " + std::to_string(targetId) +
            " not connected. Message dropped.");
        return std::string(ACK_MSG_BLOCKED) + "|TARGET_OFFLINE";
    }

    std::string wire = std::string("INCOMING_MSG ") +
                       std::to_string(senderId) + " " + message + "\n";
    send(targetSock, wire.c_str(), wire.size(), 0);

    logger->info("CentralController",
        "MSG delivered: Node " + std::to_string(senderId) +
        " -> Node " + std::to_string(targetId));
    logger->info("Logger",
        "MSG_DELIVERED | " + std::to_string(senderId) +
        "->" + std::to_string(targetId));

    return std::string(ACK_MSG_DELIVERED) + "|" +
           std::to_string(senderId) + "|" + message;
}

// ── savePolicies ───────────────────────────────────────────────────────────────
// Writes all active policies to data/policies.dat.
void CentralController::savePolicies() const {
    std::ofstream fout(policyFilePath, std::ios::trunc);
    if (!fout.is_open()) {
        logger->warn("CentralController",
            "savePolicies: Cannot open " + policyFilePath);
        return;
    }
    for (const auto& kv : policies) {
        if (!kv.second) continue;
        int nodeId = kv.first;
        std::string type = kv.second->getPolicyType();

        if (type == "GLOBAL_POLICY") {
            fout << nodeId << " GLOBAL\n";
        } else if (type == "SELECTIVE_POLICY") {
            auto* sp = dynamic_cast<SelectivePolicyState*>(kv.second);
            std::string ids;
            if (sp) {
                for (int bid : sp->getBlockedIds())
                    ids += std::to_string(bid) + ",";
                if (!ids.empty()) ids.pop_back();
            }
            fout << nodeId << " SELECTIVE " << ids << "\n";
        }
    }
    fout.flush();
    fout.close();
}

// ── loadPolicies ───────────────────────────────────────────────────────────────
// Reads policies from data/policies.dat at server startup.
void CentralController::loadPolicies() {
    std::ifstream fin(policyFilePath);
    if (!fin.is_open()) {
        logger->info("CentralController",
            "No persistent policy file found. Starting with no active policies.");
        return;
    }
    std::string line;
    int count = 0;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        int nodeId;
        std::string type;
        iss >> nodeId >> type;

        if (type == "GLOBAL") {
            policies[nodeId] = new GlobalPolicyState();
            activeClients[nodeId] = ConnectionState::CONNECTED;
            count++;
        } else if (type == "SELECTIVE") {
            std::string idsStr;
            iss >> idsStr;
            auto* sp = new SelectivePolicyState();
            if (!idsStr.empty()) {
                std::stringstream ss(idsStr);
                std::string tok;
                while (std::getline(ss, tok, ',')) {
                    if (!tok.empty())
                        sp->addBlockedId(std::stoi(tok));
                }
            }
            policies[nodeId] = sp;
            activeClients[nodeId] = ConnectionState::CONNECTED;
            count++;
        }
    }
    fin.close();
    if (count > 0)
        logger->info("CentralController",
            "Persistent policies loaded: " + std::to_string(count) + " policy(s) restored.");
}

// ── getOnlineNodes ──────────────────────────────────────────────────────────
// Returns a list of node IDs currently in CONNECTED state.
// Matches activeClients map — as per class diagram (Layer 5, D1 — Client registry).
std::vector<int> CentralController::getOnlineNodes() const {
    std::lock_guard<std::mutex> lk(const_cast<std::mutex&>(dataMtx));
    std::vector<int> online;
    for (const auto& kv : activeClients) {
        if (kv.second == ConnectionState::CONNECTED)
            online.push_back(kv.first);
    }
    return online;
}
