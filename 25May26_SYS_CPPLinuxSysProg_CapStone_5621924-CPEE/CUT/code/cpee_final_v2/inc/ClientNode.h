#ifndef CLIENT_NODE_H
#define CLIENT_NODE_H

// ClientNode — Class Diagram (Layer 1)
//
// Attributes  : -clientId : int
//               -state    : ConnectionState
//
// Methods     : +connect()
//               +registerNode()
//               +sendRequest(targetId : int)
//               +requestPolicyDeployment(type : PolicyType)
//               +removePolicy()
//               +receiveResponse()
//               +disconnect()

#include "common.h"
#include <string>

class ClientNode {
public:
    explicit ClientNode(int id);
    ~ClientNode();

    // ── Network lifecycle ───────────────────────────────────────────────────
    bool connectToServer();        // +connect()
    void disconnect();             // +disconnect()

    // ── Phase 1 / 2 handshake ──────────────────────────────────────────────
    // +registerNode() — first-time enrolment (CMD_REGISTER)
    std::string registerNode(const std::string& password);

    // authenticate using existing password (CMD_AUTHENTICATE)
    std::string authenticate(const std::string& password);

    // ── Command operations ─────────────────────────────────────────────────
    // +sendRequest(targetId : int) — SEND_REQUEST or SEND_MESSAGE
    std::string sendRequest(int targetId);
    std::string sendMessage(int targetId, const std::string& message);

    // +requestPolicyDeployment(type : PolicyType)
    std::string requestPolicyDeployment(PolicyType type,
                                        const std::string& csvIds = "");

    // +removePolicy()
    std::string removePolicy();

    // +receiveResponse() — blocking receive of one server line
    std::string receiveResponse();

    // Query online nodes
    std::string queryOnline();

    // ── Accessors ──────────────────────────────────────────────────────────
    int             getClientId()  const { return clientId; }
    ConnectionState getState()     const { return state; }
    int             getSocket()    const { return sockfd; }

private:
    int             clientId;   // -clientId : int
    ConnectionState state;      // -state    : ConnectionState
    int             sockfd;

    void sendLine(const std::string& msg);
};

#endif // CLIENT_NODE_H
