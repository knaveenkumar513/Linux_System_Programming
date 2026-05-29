// client.cpp
// CPEE — Authorized Client Node — Interactive CLI  (v0.5 — class-diagram aligned)
//
// v0.5 changes (class-diagram alignment):
//   - All network operations are now delegated to ClientNode (class diagram Layer 1).
//   - ClientNode encapsulates: clientId, state (ConnectionState), socket fd,
//     connect(), registerNode(), sendRequest(targetId), requestPolicyDeployment(type),
//     removePolicy(), receiveResponse(), disconnect().
//   - main() handles only UI / menu logic; no raw socket calls remain here.
//   - All terminal output and behaviour is IDENTICAL to v0.4.
//
// select() usage:
//   recvLineSelect()  — select() on the ClientNode socket so the client never
//                       blocks forever; wakes within 200ms to recheck g_shutdown.
//   readLineSelect()  — select() on STDIN_FILENO with 200ms timeout so
//                       g_shutdown is checked regularly (menu input loop).

#include <iostream>
#include <string>
#include <sstream>
#include <atomic>
#include <termios.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/select.h>

#include "../inc/common.h"
#include "../inc/ClientNode.h"

// ── Shutdown flag — set by SIGINT (Ctrl+C) or server shutdown ────────────────
static volatile sig_atomic_t g_shutdown = 0;
static void clientSigHandler(int) { g_shutdown = 1; }

// ── Password input with * masking ─────────────────────────────────────────────
static std::string readPassword(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();

    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    std::string pwd;
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\n' || c == '\r') {
            break;
        } else if ((c == 127 || c == '\b') && !pwd.empty()) {
            pwd.pop_back();
            std::cout << "\b \b";
            std::cout.flush();
        } else if (c >= 32) {
            pwd += c;
            std::cout << '*';
            std::cout.flush();
        }
    }
    std::cout << '\n';

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return pwd;
}

// ── recvLineSelect — select()-based socket read ───────────────────────────────
// Uses select() with a 200ms timeout so g_shutdown is checked regularly.
// Returns the received line (stripped of \r\n), or "" on error/shutdown.
static std::string recvLineSelect(int fd) {
    std::string accumulated;

    while (!g_shutdown) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(fd, &rfds);
        struct timeval tv{0, 200000};

        int r = select(fd + 1, &rfds, nullptr, nullptr, &tv);
        if (r < 0) {
            if (g_shutdown) return "";
            continue;
        }
        if (r == 0) continue;

        char buf[BUFFER_SIZE] = {};
        int n = recv(fd, buf, sizeof(buf) - 1, 0);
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
    return "";
}

// ── readLineSelect — stdin read with select() ─────────────────────────────────
static bool readLineSelect(std::string& out) {
    out.clear();
    while (!g_shutdown) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);
        struct timeval tv{0, 200000};
        int r = select(STDIN_FILENO + 1, &rfds, nullptr, nullptr, &tv);
        if (r < 0) {
            if (g_shutdown) return false;
            continue;
        }
        if (r == 0) continue;

        char c;
        ssize_t n = read(STDIN_FILENO, &c, 1);
        if (n <= 0) { g_shutdown = 1; return false; }
        if (c == '\n') return true;
        if (c != '\r') out += c;
    }
    return false;
}

// ── Background reader thread ──────────────────────────────────────────────────
struct ReaderArg {
    int               sockfd;
    int               myNodeId;
    std::atomic<bool> active;
};

static void* readerThread(void* arg) {
    ReaderArg* ra = static_cast<ReaderArg*>(arg);
    while (ra->active.load()) {
        char buf[BUFFER_SIZE] = {};
        int n = recv(ra->sockfd, buf, sizeof(buf) - 1, MSG_DONTWAIT);
        if (n > 0) {
            std::string line(buf, n);
            while (!line.empty() && (line.back() == '\n' || line.back() == '\r'))
                line.pop_back();

            if (line.rfind("INCOMING_MSG ", 0) == 0) {
                std::string rest  = line.substr(13);
                size_t      sp    = rest.find(' ');
                std::string fromId  = (sp != std::string::npos) ? rest.substr(0, sp)  : rest;
                std::string msgText = (sp != std::string::npos) ? rest.substr(sp + 1) : "";

                std::cout << "\n[MSG ] Message from Node " << fromId << "\n";
                std::cout << "[MSG ] " << msgText << "\n";
                std::cout.flush();

            } else if (line == ACK_SERVER_SHUTDOWN) {
                std::cout << "\nServer shut down. Exiting...\n";
                std::cout.flush();
                g_shutdown = 1;
                ra->active.store(false);
                return nullptr;
            }
        } else if (n == 0) {
            std::cout << "\nServer closed connection. Exiting...\n";
            std::cout.flush();
            g_shutdown = 1;
            ra->active.store(false);
            return nullptr;
        }
        usleep(100000);
    }
    return nullptr;
}

// ── Banner ────────────────────────────────────────────────────────────────────
static void printBanner() {
    std::cout << "================================================\n";
    std::cout << " CPEE Node Client — v0.4\n";
    std::cout << " Server : " << SERVER_IP << ":" << SERVER_PORT << "\n";
    std::cout << "================================================\n\n";
}

// ── Main menu ─────────────────────────────────────────────────────────────────
static void printMenu(int nodeId) {
    std::cout << "\n-----------------------------------------\n";
    std::cout << " CPEE — Main Menu — Node " << nodeId << "\n";
    std::cout << "-----------------------------------------\n";
    std::cout << " 1. Deploy Global Policy\n";
    std::cout << " 2. Deploy Selective Policy\n";
    std::cout << " 3. Retract Active Policy\n";
    std::cout << " 4. View Online Nodes\n";
    std::cout << " 5. Send Message to Node\n";
    std::cout << " 6. Exit\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "Enter choice: ";
    std::cout.flush();
}

// ── Pretty-print server response ──────────────────────────────────────────────
static void printResponse(const std::string& resp) {
    std::cout << "\n-------------------------------\n";

    if (resp == ACK_REGISTER_OK) {
        std::cout << "[INFO ] REGISTER_OK\n"
                  << "[INFO ] Node enrolled successfully.\n"
                  << "        Use AUTHENTICATE on future connections.\n";

    } else if (resp == ACK_AUTH_OK) {
        std::cout << "[INFO ] AUTH_OK — Authentication successful.\n";

    } else if (resp == ERR_ALREADY_REGISTERED) {
        std::cout << "[WARN ] E_ALREADY_REGISTERED\n"
                  << "[WARN ] This Node ID is already enrolled.\n"
                  << "        Use option 2 (AUTHENTICATE) to connect.\n";

    } else if (resp == ERR_UNAUTHORIZED) {
        std::cout << "[FATAL] E_UNAUTHORIZED\n"
                  << "[FATAL] Node ID not found in registry.\n"
                  << "        Register this Node ID first using option 1.\n";

    } else if (resp == ERR_WRONG_PASSWORD) {
        std::cout << "[FATAL] E_WRONG_PASSWORD\n"
                  << "[FATAL] Incorrect password for this Node ID.\n"
                  << "        Try again with the correct password.\n";

    } else if (resp.rfind(std::string(ACK_POLICY_DEPLOYED) + "|GLOBAL", 0) == 0) {
        std::cout << " ACK: POLICY_DEPLOYED\n"
                  << " Type: COMPREHENSIVE (Global)\n"
                  << " All inbound sessions/messages BLOCKED\n";

    } else if (resp.rfind(std::string(ACK_POLICY_DEPLOYED) + "|SELECTIVE", 0) == 0) {
        std::string ids = (resp.size() > 26) ? resp.substr(26) : "none";
        std::cout << " ACK: POLICY_DEPLOYED\n"
                  << " Type: GRANULAR (Selective)\n"
                  << " Blocked IDs : " << ids << "\n"
                  << " Others      : ALLOWED\n";

    } else if (resp == ACK_POLICY_RETRACTED) {
        std::cout << " ACK: POLICY_RETRACTED\n"
                  << " Node state  -> IDLE\n";

    } else if (resp.rfind(std::string(ACK_ALLOWED), 0) == 0) {
        std::string detail = (resp.size() > 8) ? resp.substr(8) : "";
        std::cout << " ACK: REQUEST ALLOWED — Connection PERMITTED\n";
        if (!detail.empty())
            std::cout << " Policy : " << detail << "\n";

    } else if (resp.rfind(std::string(ACK_BLOCKED), 0) == 0) {
        std::string detail = (resp.size() > 8) ? resp.substr(8) : "";
        std::cout << " ACK: REQUEST BLOCKED\n";
        if (detail.find("TARGET_NOT_REGISTERED") != std::string::npos)
            std::cout << " Reason: Target Node is NOT registered in the system.\n"
                      << "         That Node ID has never been registered.\n";
        else if (detail.find("TARGET_OFFLINE") != std::string::npos)
            std::cout << " Reason: Target Node is registered but NOT currently connected.\n"
                      << "         Ask them to connect first before sending a request.\n";
        else if (detail.find("GLOBAL") != std::string::npos)
            std::cout << " Reason: GLOBAL_POLICY ACTIVE — full signal blockade.\n";
        else
            std::cout << " Reason: SELECTIVE_POLICY — caller in block list.\n";

    } else if (resp.rfind(std::string(ACK_MSG_DELIVERED), 0) == 0) {
        std::string rest = resp.substr(std::string(ACK_MSG_DELIVERED).size() + 1);
        size_t pipe = rest.find('|');
        std::string msgText = (pipe != std::string::npos) ? rest.substr(pipe + 1) : rest;
        std::cout << " MSG_DELIVERED\n"
                  << "   \"" << msgText << "\" delivered to target.\n";

    } else if (resp.rfind(std::string(ACK_MSG_BLOCKED), 0) == 0) {
        std::string reason = (resp.size() > std::string(ACK_MSG_BLOCKED).size() + 1)
                             ? resp.substr(std::string(ACK_MSG_BLOCKED).size() + 1)
                             : "UNKNOWN";
        std::cout << " MSG_BLOCKED\n";
        if (reason == "TARGET_NOT_REGISTERED")
            std::cout << "   Target Node is NOT registered in the system.\n"
                      << "   Ask them to register first before messaging.\n";
        else if (reason == "TARGET_OFFLINE")
            std::cout << "   Target is registered but not currently connected.\n";
        else if (reason.find("GLOBAL") != std::string::npos)
            std::cout << "   Target has GLOBAL policy — all messages blocked.\n";
        else
            std::cout << "   Target's SELECTIVE policy blocked your message.\n";

    } else if (resp == ERR_RETRACT_REQUIRED) {
        std::cout << "[WARN ] E_RETRACT_REQUIRED\n"
                  << "[WARN ] A different policy is already active.\n"
                  << "        Retract it first, then deploy the new policy.\n";

    } else if (resp == ERR_POLICY_ACTIVE) {
        std::cout << "[WARN ] E_POLICY_ALREADY_ACTIVE\n"
                  << "[WARN ] Retract current policy before deploying a new one.\n";

    } else if (resp == ERR_NO_ACTIVE_POLICY) {
        std::cout << "[WARN ] E_NO_ACTIVE_POLICY: No policy to retract.\n";

    } else if (resp == ACK_DISCONNECTED) {
        std::cout << " Disconnected from server.\n";

    } else if (resp.rfind(std::string(ACK_ONLINE_NODES), 0) == 0) {
        std::string nodeList = (resp.size() > std::string(ACK_ONLINE_NODES).size() + 1)
                               ? resp.substr(std::string(ACK_ONLINE_NODES).size() + 1)
                               : "";
        std::cout << " Online Nodes\n";
        std::cout << " -------------\n";
        if (nodeList.empty()) {
            std::cout << " (no other nodes currently online)\n";
        } else {
            std::istringstream ss(nodeList);
            std::string tok;
            int count = 0;
            while (std::getline(ss, tok, ',')) {
                if (!tok.empty()) {
                    std::cout << "   Node " << tok << " — CONNECTED\n";
                    ++count;
                }
            }
            std::cout << " Total: " << count << " node(s) online\n";
        }

    } else {
        std::cout << " Response: " << resp << "\n";
    }

    std::cout << "-------------------------------\n";
}

// ── main ──────────────────────────────────────────────────────────────────────
int main() {
    // ── Register SIGINT handler ───────────────────────────────────────────
    struct sigaction sa{};
    sa.sa_handler = clientSigHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);

    printBanner();

    // ── Get Node ID ───────────────────────────────────────────────────────
    int nodeId;
    std::cout << "Enter Node ID: ";
    std::cin >> nodeId;
    std::cin.ignore();

    // ── Create ClientNode (class diagram: Layer 1) ─────────────────────────
    ClientNode node(nodeId);

    // ── Access mode selection ─────────────────────────────────────────────
    std::cout << "\n-------------------------------\n";
    std::cout << " Access Mode\n";
    std::cout << "-------------------------------\n";
    std::cout << " 1. REGISTER    — First-time enrolment (set a password)\n";
    std::cout << " 2. AUTHENTICATE— Login with existing password\n";
    std::cout << "-------------------------------\n";
    std::cout << "Enter choice [1/2]: ";
    int accessMode;
    std::cin >> accessMode;
    std::cin.ignore();

    if (accessMode != 1 && accessMode != 2) {
        std::cerr << "[FATAL] Invalid choice. Exiting.\n";
        return 1;
    }

    // ── Password input (masked) ───────────────────────────────────────────
    std::string password;
    if (accessMode == 1) {
        password = readPassword("Set password   : ");
        std::string confirm = readPassword("Confirm password: ");
        if (password != confirm) {
            std::cerr << "[FATAL] Passwords do not match. Exiting.\n";
            return 1;
        }
        if (password.empty()) {
            std::cerr << "[FATAL] Password cannot be empty. Exiting.\n";
            return 1;
        }
    } else {
        password = readPassword("Enter password : ");
    }

    // ── Connect via ClientNode::connect() ─────────────────────────────────
    if (!node.connectToServer()) {
        return 1;
    }

    // ── Register or Authenticate via ClientNode ───────────────────────────
    std::string accessResp;
    if (accessMode == 1) {
        std::cout << "[INFO ] Registering Node " << nodeId << "...\n";
        // ClientNode::registerNode() → CMD_REGISTER
        accessResp = node.registerNode(password);
    } else {
        std::cout << "[INFO ] Authenticating Node " << nodeId << "...\n";
        // ClientNode::authenticate() → CMD_AUTHENTICATE (receiveResponse internally)
        accessResp = node.authenticate(password);
    }
    printResponse(accessResp);

    if (accessResp == ERR_ALREADY_REGISTERED ||
        accessResp == ERR_UNAUTHORIZED       ||
        accessResp == ERR_WRONG_PASSWORD) {
        return 1;
    }

    // After REGISTER_OK — auto-authenticate on same connection
    if (accessResp == ACK_REGISTER_OK) {
        std::cout << "[INFO ] Registered. Authenticating automatically...\n";
        accessResp = node.authenticate(password);
        printResponse(accessResp);
        if (accessResp != ACK_AUTH_OK) {
            return 1;
        }
    }

    // ── Start background reader thread for incoming messages ──────────────
    ReaderArg ra;
    ra.sockfd   = node.getSocket();
    ra.myNodeId = nodeId;
    ra.active.store(true);
    pthread_t readerTid;
    pthread_create(&readerTid, nullptr, readerThread, &ra);

    // ── Main CLI menu loop ────────────────────────────────────────────────
    while (!g_shutdown) {
        printMenu(nodeId);

        std::string line;
        if (!readLineSelect(line)) break;

        int choice = 0;
        try { choice = std::stoi(line); } catch (...) { choice = -1; }

        if (g_shutdown) break;

        if (choice == 1) {
            // ClientNode::requestPolicyDeployment(GLOBAL_POLICY)
            std::cout << "[INFO ] Deploying Global Policy...\n";
            std::string resp = node.requestPolicyDeployment(PolicyType::GLOBAL_POLICY);
            printResponse(resp);

        } else if (choice == 2) {
            // ClientNode::requestPolicyDeployment(SELECTIVE_POLICY, ids)
            std::string csv;
            std::cout << "Node IDs to block (comma-separated, e.g. 102,103): ";
            std::cout.flush();
            if (!readLineSelect(csv)) break;
            std::string resp = node.requestPolicyDeployment(
                PolicyType::SELECTIVE_POLICY, csv);
            printResponse(resp);

        } else if (choice == 3) {
            // ClientNode::removePolicy()
            std::cout << "[INFO ] Retracting active policy...\n";
            printResponse(node.removePolicy());

        } else if (choice == 4) {
            std::cout << "[INFO ] Querying online nodes...\n";
            printResponse(node.queryOnline());

        } else if (choice == 5) {
            // ClientNode::sendMessage(targetId, message)
            std::cout << "Target Node ID : ";
            std::cout.flush();
            std::string tid;
            if (!readLineSelect(tid)) break;
            int targetId = 0;
            try { targetId = std::stoi(tid); } catch (...) {}
            std::cout << "Message        : ";
            std::cout.flush();
            std::string message;
            if (!readLineSelect(message)) break;
            if (message.empty()) {
                std::cout << "[WARN ] Empty message not sent.\n";
                continue;
            }
            printResponse(node.sendMessage(targetId, message));

        } else if (choice == 6) {
            ra.active.store(false);
            // ClientNode::disconnect() sends CMD_DISCONNECT
            // We send manually here to capture and print the ACK
            std::string out = std::string(CMD_DISCONNECT) + "\n";
            send(node.getSocket(), out.c_str(), out.size(), 0);
            printResponse(recvLineSelect(node.getSocket()));
            break;

        } else {
            std::cout << "[WARN ] Invalid choice. Enter 1-6.\n";
        }
    }

    // ── Graceful shutdown (Ctrl+C or server shutdown) ─────────────────────
    if (g_shutdown) {
        ra.active.store(false);
        std::string out = std::string(CMD_DISCONNECT) + "\n";
        send(node.getSocket(), out.c_str(), out.size(), 0);
        recvLineSelect(node.getSocket());
    }

    ra.active.store(false);
    pthread_join(readerTid, nullptr);
    close(node.getSocket());
    std::cout << "[INFO ] Connection closed. Goodbye.\n";
    return 0;
}
