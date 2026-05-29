// ClientNode.cpp
// Implements ClientNode — the client-side actor in the class diagram (Layer 1).
// All socket I/O that was previously scattered in client.cpp is encapsulated here.
// The main() in client.cpp now only drives the UI; all network operations go
// through this class.

#include "../inc/ClientNode.h"
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

// ── Constructor / Destructor ──────────────────────────────────────────────────
ClientNode::ClientNode(int id)
    : clientId(id),
      state(ConnectionState::DISCONNECTED),
      sockfd(-1)
{}

ClientNode::~ClientNode() {
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
}

// ── connect() ─────────────────────────────────────────────────────────────────
// +connect() — create TCP socket and connect to CentralController.
bool ClientNode::connectToServer() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        std::cerr << "[FATAL] E_SOCKET_ERROR: socket() failed.\n";
        return false;
    }

    sockaddr_in srvAddr{};
    srvAddr.sin_family = AF_INET;
    srvAddr.sin_port   = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &srvAddr.sin_addr);

    std::cout << "\n[INFO ] Connecting to " << SERVER_IP
              << ":" << SERVER_PORT << " ...\n";

    if (connect(sockfd, reinterpret_cast<sockaddr*>(&srvAddr),
                sizeof(srvAddr)) < 0) {
        std::cerr << "[FATAL] E_SOCKET_ERROR: Connection failed. "
                  << "Ensure server is running.\n";
        close(sockfd);
        sockfd = -1;
        return false;
    }

    state = ConnectionState::CONNECTED;
    std::cout << "[INFO ] Connection established.\n";
    return true;
}

// ── disconnect() ──────────────────────────────────────────────────────────────
// +disconnect() — send CMD_DISCONNECT, close socket, update state.
void ClientNode::disconnect() {
    if (sockfd >= 0) {
        sendLine(CMD_DISCONNECT);
        close(sockfd);
        sockfd = -1;
    }
    state = ConnectionState::DISCONNECTED;
}

// ── sendLine (private helper) ─────────────────────────────────────────────────
void ClientNode::sendLine(const std::string& msg) {
    std::string out = msg + "\n";
    send(sockfd, out.c_str(), out.size(), 0);
}

// ── registerNode() ────────────────────────────────────────────────────────────
// +registerNode() — CMD_REGISTER <id> <password>
std::string ClientNode::registerNode(const std::string& password) {
    sendLine(std::string(CMD_REGISTER) + " " +
             std::to_string(clientId) + " " + password);
    return receiveResponse();
}

// ── authenticate() ────────────────────────────────────────────────────────────
std::string ClientNode::authenticate(const std::string& password) {
    sendLine(std::string(CMD_AUTHENTICATE) + " " +
             std::to_string(clientId) + " " + password);
    return receiveResponse();
}

// ── sendRequest() ─────────────────────────────────────────────────────────────
// +sendRequest(targetId : int) — CMD_SEND_REQUEST <targetId>
std::string ClientNode::sendRequest(int targetId) {
    sendLine(std::string(CMD_SEND_REQUEST) + " " + std::to_string(targetId));
    return receiveResponse();
}

// ── sendMessage() ─────────────────────────────────────────────────────────────
std::string ClientNode::sendMessage(int targetId, const std::string& message) {
    sendLine(std::string(CMD_SEND_MESSAGE) + " " +
             std::to_string(targetId) + " " + message);
    return receiveResponse();
}

// ── requestPolicyDeployment() ─────────────────────────────────────────────────
// +requestPolicyDeployment(type : PolicyType)
std::string ClientNode::requestPolicyDeployment(PolicyType type,
                                                 const std::string& csvIds) {
    if (type == PolicyType::GLOBAL_POLICY) {
        sendLine(CMD_DEPLOY_GLOBAL);
    } else if (type == PolicyType::SELECTIVE_POLICY) {
        sendLine(std::string(CMD_DEPLOY_SELECTIVE) + " " + csvIds);
    }
    return receiveResponse();
}

// ── removePolicy() ────────────────────────────────────────────────────────────
// +removePolicy()
std::string ClientNode::removePolicy() {
    sendLine(CMD_RETRACT);
    return receiveResponse();
}

// ── queryOnline() ─────────────────────────────────────────────────────────────
std::string ClientNode::queryOnline() {
    sendLine(CMD_QUERY_ONLINE);
    return receiveResponse();
}

// ── receiveResponse() ─────────────────────────────────────────────────────────
// +receiveResponse() — read one '\n'-terminated line from the server.
std::string ClientNode::receiveResponse() {
    std::string accumulated;
    char        buf[BUFFER_SIZE] = {};

    while (true) {
        int n = recv(sockfd, buf, sizeof(buf) - 1, 0);
        if (n <= 0) return "";

        accumulated.append(buf, n);

        size_t pos = accumulated.find('\n');
        if (pos != std::string::npos) {
            std::string line = accumulated.substr(0, pos);
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            return line;
        }
    }
}
