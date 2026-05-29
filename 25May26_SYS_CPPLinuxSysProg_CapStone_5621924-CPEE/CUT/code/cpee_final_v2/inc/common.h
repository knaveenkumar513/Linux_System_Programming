#ifndef COMMON_H
#define COMMON_H

// ── ConnectionState enum ──────────────────────────────────────────────────────
enum class ConnectionState {
    CONNECTED,
    BLOCKED,
    DISCONNECTED
};

// ── PolicyType enum ───────────────────────────────────────────────────────────
enum class PolicyType {
    GLOBAL_POLICY,
    SELECTIVE_POLICY,
    NO_POLICY
};

// ── Server / protocol constants ───────────────────────────────────────────────
#define SERVER_IP       "127.0.0.1"
#define SERVER_PORT     8080
#define MAX_CLIENTS     10
#define BUFFER_SIZE     1024

// ── Wire commands (client → server) ──────────────────────────────────────────
#define CMD_REGISTER            "REGISTER"
#define CMD_AUTHENTICATE        "AUTHENTICATE"
#define CMD_DEPLOY_GLOBAL       "DEPLOY_GLOBAL"
#define CMD_DEPLOY_SELECTIVE    "DEPLOY_SELECTIVE"
#define CMD_RETRACT             "RETRACT"
#define CMD_SEND_REQUEST        "SEND_REQUEST"
#define CMD_SEND_MESSAGE        "SEND_MESSAGE"
#define CMD_DISCONNECT          "DISCONNECT"
#define CMD_QUERY_ONLINE        "QUERY_ONLINE"

// ── Server acknowledgements (server → client) ─────────────────────────────────
#define ACK_REGISTER_OK         "REGISTER_OK"
#define ACK_AUTH_OK             "AUTH_OK"
#define ACK_AUTH_FAIL           "AUTH_FAIL"
#define ACK_POLICY_DEPLOYED     "POLICY_DEPLOYED"
#define ACK_POLICY_RETRACTED    "POLICY_RETRACTED"
#define ACK_ALLOWED             "ALLOWED"
#define ACK_BLOCKED             "BLOCKED"
#define ACK_MSG_DELIVERED       "MSG_DELIVERED"
#define ACK_MSG_BLOCKED         "MSG_BLOCKED"
#define ACK_DISCONNECTED        "DISCONNECTED"
#define ACK_SERVER_SHUTDOWN     "SERVER_SHUTDOWN"
#define ACK_ONLINE_NODES        "ONLINE_NODES"

// ── Error codes ───────────────────────────────────────────────────────────────
#define ERR_UNAUTHORIZED        "E_UNAUTHORIZED"
#define ERR_ALREADY_REGISTERED  "E_ALREADY_REGISTERED"
#define ERR_WRONG_PASSWORD      "E_WRONG_PASSWORD"
#define ERR_POLICY_ACTIVE       "E_POLICY_ALREADY_ACTIVE"   // FR_08: same-type redeploy
#define ERR_RETRACT_REQUIRED    "E_RETRACT_REQUIRED"        // FR_04: different-type, must retract first
#define ERR_NO_ACTIVE_POLICY    "E_NO_ACTIVE_POLICY"
#define ERR_INVALID_POLICY      "E_INVALID_POLICY_TYPE"
#define ERR_NODE_DISCONNECTED   "E_NODE_DISCONNECTED"
#define ERR_SOCKET_ERROR        "E_SOCKET_ERROR"

#endif // COMMON_H
