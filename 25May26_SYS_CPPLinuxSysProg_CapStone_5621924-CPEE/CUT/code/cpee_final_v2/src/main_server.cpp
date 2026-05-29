// main_server.cpp
// CPEE — Central Controller TCP Server  (v0.3 — select() edition)
//
// Two-phase access control:
//   Phase 1 → CMD_REGISTER     : client first connects and enrolls its Node ID
//             (ID added to registry dynamically — no pre-configured IDs)
//   Phase 2 → CMD_AUTHENTICATE : client reconnects and authenticates against
//             the registry populated in Phase 1
//
// CPEE_FR_03, FR_05 : select()-based multiplexing — handles multiple clients
//                     in a single-threaded event loop (no pthreads per client)
// CPEE_NF_01         : Linux / POSIX / TCP-IP
//
// select() replaces per-client pthread threads.
// All class names, headers, and folder structure are unchanged.

#include <iostream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <map>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

#include "../inc/CentralController.h"
#include "../inc/common.h"
#include "../inc/Logger.h"

// ── Self-pipe: wakes select() the instant SIGINT/SIGTERM fires ───────────────
static int g_pipeFd[2] = {-1, -1};   // [0]=read end  [1]=write end
static volatile sig_atomic_t g_shutdown = 0;
static void signalHandler(int sig) {
    g_shutdown = 1;
    char b = static_cast<char>(sig);
    write(g_pipeFd[1], &b, 1);
}

// ── Per-client connection state ───────────────────────────────────────────────
// Tracks each connected fd through the two-phase handshake and into the
// command loop. Because select() is single-threaded we use a plain std::map.

enum class ClientPhase {
    WAITING_FOR_HANDSHAKE,  // first message not yet received
    IN_COMMAND_LOOP         // registered / authenticated — normal commands
};

struct ClientState {
    int          fd;
    int          nodeId;
    ClientPhase  phase;
    std::string  recvBuf;   // partial-line accumulation buffer
};

// ── Utility helpers ───────────────────────────────────────────────────────────
static void sendMsg(int fd, const std::string& msg) {
    std::string out = msg + "\n";
    send(fd, out.c_str(), out.size(), 0);
}

// Extract one complete '\n'-terminated line from buf.
// If found, removes it (including '\n') from buf and returns true.
// Otherwise returns false and leaves buf unchanged.
static bool extractLine(std::string& buf, std::string& line) {
    size_t pos = buf.find('\n');
    if (pos == std::string::npos)
        return false;
    line = buf.substr(0, pos);
    // Strip trailing '\r' for Windows-style CRLF
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    buf.erase(0, pos + 1);
    return true;
}

static std::vector<int> parseIds(const std::string& csv) {
    std::vector<int> ids;
    std::istringstream ss(csv);
    std::string tok;
    while (std::getline(ss, tok, ',')) {
        try { ids.push_back(std::stoi(tok)); } catch (...) {}
    }
    return ids;
}

// ── Process a complete line for a client in the HANDSHAKE phase ───────────────
// Returns false if the connection should be closed.
static bool handleHandshake(ClientState& cs,
                             CentralController* cc,
                             Logger* log,
                             const std::string& line) {
    std::istringstream ss(line);
    std::string cmd;
    int nodeId = 0;
    ss >> cmd >> nodeId;

    if (nodeId <= 0) {
        log->fatal("Server", "Invalid Node ID received. Closing socket.");
        sendMsg(cs.fd, ERR_UNAUTHORIZED);
        return false;
    }

    if (cmd == CMD_REGISTER) {
        std::string password;
        ss >> password;

        log->info("Server",
            "CMD_REGISTER received for Node " + std::to_string(nodeId));

        std::string resp = cc->enrollClient(nodeId, password);
        sendMsg(cs.fd, resp);

        if (resp == ERR_ALREADY_REGISTERED) {
            log->warn("Server",
                "Node " + std::to_string(nodeId) +
                " already registered. Client should use AUTHENTICATE. Closing.");
            return false;
        }

        log->info("Server",
            "Node " + std::to_string(nodeId) +
            " enrolled. Staying connected — waiting for AUTHENTICATE.");
        // Stay in HANDSHAKE phase so the client can immediately send AUTHENTICATE
        // on the same connection without reconnecting.
        return true;

    } else if (cmd == CMD_AUTHENTICATE) {
        std::string password;
        ss >> password;

        log->info("Server",
            "CMD_AUTHENTICATE received for Node " + std::to_string(nodeId));

        std::string resp = cc->authenticateClient(nodeId, password);
        sendMsg(cs.fd, resp);

        if (resp == ERR_UNAUTHORIZED || resp == ERR_WRONG_PASSWORD) {
            log->fatal("Server",
                "Node " + std::to_string(nodeId) +
                " auth failed (" + resp + "). Socket closed.");
            return false;
        }

        log->info("Server",
            "Node " + std::to_string(nodeId) + " authenticated. Entering command loop.");
        cc->registerSocket(nodeId, cs.fd);
        cs.nodeId = nodeId;
        cs.phase  = ClientPhase::IN_COMMAND_LOOP;
        return true;

    } else {
        log->fatal("Server",
            "First command must be REGISTER or AUTHENTICATE. "
            "Got: '" + cmd + "'. Closing socket.");
        sendMsg(cs.fd, ERR_UNAUTHORIZED);
        return false;
    }
}

// ── Process a complete line for a client in the COMMAND LOOP phase ────────────
// Returns false if the connection should be closed.
static bool handleCommand(ClientState& cs,
                           CentralController* cc,
                           Logger* log,
                           const std::string& req) {
    int nodeId = cs.nodeId;

    log->debug("Server",
        "Received from Node " + std::to_string(nodeId) + ": " + req);

    std::istringstream rs(req);
    std::string rcmd;
    rs >> rcmd;

    // DEPLOY_GLOBAL ────────────────────────────────────────────────────────
    if (rcmd == CMD_DEPLOY_GLOBAL) {
        std::string resp = cc->deployPolicy(nodeId, "GLOBAL");
        sendMsg(cs.fd, resp);

    // DEPLOY_SELECTIVE <id1,id2,...> ───────────────────────────────────────
    } else if (rcmd == CMD_DEPLOY_SELECTIVE) {
        std::string csv;
        rs >> csv;
        std::vector<int> ids = parseIds(csv);
        std::string resp = cc->deployPolicy(nodeId, "SELECTIVE", ids);
        sendMsg(cs.fd, resp);

    // RETRACT ─────────────────────────────────────────────────────────────
    } else if (rcmd == CMD_RETRACT) {
        log->info("CentralController",
            "Request from Node " + std::to_string(nodeId) + ": RETRACT_POLICY");
        std::string resp = cc->removePolicy(nodeId);
        sendMsg(cs.fd, resp);

    // SEND_REQUEST <targetId> ─────────────────────────────────────────────
    } else if (rcmd == CMD_SEND_REQUEST) {
        int targetId = 0;
        rs >> targetId;
        std::string resp = cc->processRequest(nodeId, targetId);
        sendMsg(cs.fd, resp);

    // SEND_MESSAGE <targetId> <message...> ────────────────────────────────
    } else if (rcmd == CMD_SEND_MESSAGE) {
        int targetId = 0;
        rs >> targetId;
        std::string message;
        std::getline(rs, message);
        if (!message.empty() && message.front() == ' ')
            message.erase(0, 1);
        std::string resp = cc->sendMessage(nodeId, targetId, message);
        sendMsg(cs.fd, resp);

    } else if (rcmd == CMD_DISCONNECT) {
        cc->unregisterSocket(nodeId);
        cc->disconnectClient(nodeId);
        sendMsg(cs.fd, ACK_DISCONNECTED);
        return false;   // close after ACK

    // QUERY_ONLINE — return list of currently connected node IDs ──────────
    } else if (rcmd == CMD_QUERY_ONLINE) {
        log->info("CentralController",
            "Request from Node " + std::to_string(nodeId) + ": QUERY_ONLINE");
        std::vector<int> online = cc->getOnlineNodes();
        std::string payload = ACK_ONLINE_NODES;
        payload += "|";
        for (size_t i = 0; i < online.size(); ++i) {
            if (i > 0) payload += ",";
            payload += std::to_string(online[i]);
        }
        sendMsg(cs.fd, payload);

    } else {
        log->warn("Server",
            "Unknown command from Node " + std::to_string(nodeId) +
            ": '" + rcmd + "'");
        sendMsg(cs.fd, ERR_INVALID_POLICY);
    }

    return true;
}

// ── main ──────────────────────────────────────────────────────────────────────
int main() {
    auto* log = Logger::getInstance();
    auto* cc  = CentralController::getInstance();
    (void)cc;

    std::cout << "================================================\n";
    std::cout << " CPEE — Communication Policy Enforcement Engine\n";
    std::cout << " Version 0.3  |  Linux  |  TCP/IP  |  select()\n";
    std::cout << " Dynamic Registration + Authentication\n";
    std::cout << "================================================\n\n";

    log->info("CentralController",
        "CentralController instance created (Singleton). Registry starts empty.");
    log->info("Logger", "Logger instance created (Singleton).");
    log->info("Server",
        "select()-based multiplexing enabled — single-threaded event loop.");
    log->info("Server",
        "Dynamic node registration enabled — no pre-configured IDs.");

    // ── TCP server socket (CPEE_NF_01) ────────────────────────────────────
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        log->fatal("Server", "E_SOCKET_ERROR: socket() failed.");
        return 1;
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(SERVER_PORT);

    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        log->fatal("Server",
            "E_SOCKET_ERROR: bind() failed on port " +
            std::to_string(SERVER_PORT) + ".");
        return 1;
    }

    log->info("Server",
        "Socket created. Bound to 0.0.0.0:" + std::to_string(SERVER_PORT));

    if (listen(serverFd, MAX_CLIENTS) < 0) {
        log->fatal("Server", "E_SOCKET_ERROR: listen() failed.");
        return 1;
    }

    // ── Self-pipe + signal handlers (SIGINT / SIGTERM) ────────────────────
    if (pipe(g_pipeFd) < 0) {
        log->fatal("Server", "pipe() failed — cannot set up signal self-pipe.");
        return 1;
    }
    struct sigaction sa{};
    sa.sa_handler = signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT,  &sa, nullptr);
    sigaction(SIGTERM, &sa, nullptr);
    log->info("Server", "Signal handlers registered (SIGINT/SIGTERM).");

    log->info("Server", "Listening for incoming connections...");
    std::cout << "\nWaiting for nodes to register/authenticate...  "
              << "(Ctrl+C to shut down)\n\n";

    // ── Client table ──────────────────────────────────────────────────────
    // keyed by fd — no threads, everything handled in the event loop below
    std::map<int, ClientState> clients;

    // ── select() event loop ───────────────────────────────────────────────
    while (!g_shutdown) {
        fd_set readfds;
        FD_ZERO(&readfds);

        // Always watch the listening socket and the signal self-pipe
        FD_SET(serverFd, &readfds);
        FD_SET(g_pipeFd[0], &readfds);
        int maxfd = std::max(serverFd, g_pipeFd[0]);

        // Watch every connected client socket
        for (auto& kv : clients) {
            FD_SET(kv.first, &readfds);
            if (kv.first > maxfd)
                maxfd = kv.first;
        }

        // Block until at least one fd is ready (no timeout — indefinite wait)
        int activity = select(maxfd + 1, &readfds, nullptr, nullptr, nullptr);
        if (activity < 0) {
            if (g_shutdown) break;   // signal interrupted select — exit loop
            log->warn("Server", "select() returned error — continuing.");
            continue;
        }

        // ── Signal pipe fired — Ctrl+C / SIGTERM received ─────────────────
        if (FD_ISSET(g_pipeFd[0], &readfds)) {
            char b; read(g_pipeFd[0], &b, 1);   // drain the byte
            break;                                // → graceful shutdown below
        }

        // ── New incoming connection ────────────────────────────────────────
        if (FD_ISSET(serverFd, &readfds)) {
            sockaddr_in clientAddr{};
            socklen_t   len = sizeof(clientAddr);
            int clientFd = accept(serverFd, (sockaddr*)&clientAddr, &len);

            if (clientFd < 0) {
                log->warn("Server", "accept() returned error — continuing.");
            } else {
                log->info("Server",
                    "New connection from " +
                    std::string(inet_ntoa(clientAddr.sin_addr)) +
                    " (fd=" + std::to_string(clientFd) + ")");

                ClientState cs;
                cs.fd      = clientFd;
                cs.nodeId  = 0;
                cs.phase   = ClientPhase::WAITING_FOR_HANDSHAKE;
                clients[clientFd] = cs;
            }
        }

        // ── Data from existing clients ────────────────────────────────────
        // Collect fds to close after iterating (avoid modifying map mid-loop)
        std::vector<int> toClose;

        for (auto& kv : clients) {
            int fd = kv.first;
            if (!FD_ISSET(fd, &readfds))
                continue;

            ClientState& cs = kv.second;

            // Read available data into the accumulation buffer
            char buf[BUFFER_SIZE] = {};
            int  n = recv(fd, buf, sizeof(buf) - 1, 0);

            if (n <= 0) {
                // Client disconnected (n == 0) or socket error (n < 0)
                if (cs.phase == ClientPhase::IN_COMMAND_LOOP && cs.nodeId != 0) {
                    log->warn("Server",
                        "Node " + std::to_string(cs.nodeId) +
                        " disconnected unexpectedly (fd=" + std::to_string(fd) + ").");
                    cc->unregisterSocket(cs.nodeId);
                    cc->disconnectClient(cs.nodeId);
                } else {
                    log->warn("Server",
                        "Unauthenticated fd=" + std::to_string(fd) +
                        " disconnected before handshake.");
                }
                toClose.push_back(fd);
                continue;
            }

            cs.recvBuf.append(buf, n);

            // Process all complete lines in the buffer
            std::string line;
            bool keepOpen = true;
            while (keepOpen && extractLine(cs.recvBuf, line)) {
                if (cs.phase == ClientPhase::WAITING_FOR_HANDSHAKE) {
                    keepOpen = handleHandshake(cs, cc, log, line);
                } else {
                    keepOpen = handleCommand(cs, cc, log, line);
                }
            }

            if (!keepOpen) {
                if (cs.phase == ClientPhase::IN_COMMAND_LOOP && cs.nodeId != 0) {
                    log->info("Server",
                        "Closing connection for Node " + std::to_string(cs.nodeId));
                }
                toClose.push_back(fd);
            }
        }

        // ── Clean up closed connections ───────────────────────────────────
        for (int fd : toClose) {
            close(fd);
            clients.erase(fd);
            log->debug("Server",
                "fd=" + std::to_string(fd) + " closed and removed from client table.");
        }
    }

    // ── Graceful shutdown: notify every connected client then close all ────
    std::cout << "\nServer shutting down...\n";
    log->warn("Server",
        "SIGINT/SIGTERM received — sending SERVER_SHUTDOWN to all connected nodes.");
    for (auto& kv : clients) {
        ClientState& cs = kv.second;
        sendMsg(cs.fd, ACK_SERVER_SHUTDOWN);   // client sees this and exits
        if (cs.phase == ClientPhase::IN_COMMAND_LOOP && cs.nodeId != 0) {
            log->warn("Server",
                "Closing Node " + std::to_string(cs.nodeId) +
                " (fd=" + std::to_string(cs.fd) + ") — server shutdown.");
            cc->unregisterSocket(cs.nodeId);
            cc->disconnectClient(cs.nodeId);
        }
        close(cs.fd);
    }
    clients.clear();
    close(serverFd);
    close(g_pipeFd[0]);
    close(g_pipeFd[1]);
    log->info("Server", "All connections closed. Server shut down cleanly.");
    return 0;
}