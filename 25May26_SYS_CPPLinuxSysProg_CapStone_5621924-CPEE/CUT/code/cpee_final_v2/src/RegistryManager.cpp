#include "../inc/RegistryManager.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iostream>
#include <sys/stat.h>
#include <unistd.h>
#include <climits>
#include <libgen.h>
#include <cstring>

// ── resolveRegistryPath ───────────────────────────────────────────────────────
// Resolves absolute path to <project>/data/registry.dat using /proc/self/exe.
// CWD-independent: works no matter which directory the server is launched from.
std::string RegistryManager::resolveRegistryPath() {
    char exePath[PATH_MAX] = {};
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    if (len <= 0)
        return "../data/registry.dat";   // fallback

    exePath[len] = '\0';
    char pathCopy[PATH_MAX];
    strncpy(pathCopy, exePath, sizeof(pathCopy) - 1);
    std::string binDir = dirname(pathCopy);
    return binDir + "/../data/registry.dat";
}

// ── Constructor ───────────────────────────────────────────────────────────────
RegistryManager::RegistryManager() {
    registryPath = resolveRegistryPath();

    // Ensure data/ directory exists
    char pathCopy[PATH_MAX];
    strncpy(pathCopy, registryPath.c_str(), sizeof(pathCopy) - 1);
    std::string dataDir = dirname(pathCopy);
    mkdir(dataDir.c_str(), 0755);

    loadFromFile();
}

// ── loadFromFile ──────────────────────────────────────────────────────────────
void RegistryManager::loadFromFile() {
    std::ifstream fin(registryPath);
    if (!fin.is_open())
        return;   // No file yet — fresh start

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        int id;
        std::string pw;
        if (iss >> id >> pw)
            nodePasswords[id] = pw;
    }
    fin.close();
}

// ── saveToFile ────────────────────────────────────────────────────────────────
void RegistryManager::saveToFile() const {
    std::ofstream fout(registryPath, std::ios::trunc);
    if (!fout.is_open()) {
        std::cerr << "[RegistryManager] WARNING: Cannot write to "
                  << registryPath << "\n";
        return;
    }
    for (const auto& kv : nodePasswords)
        fout << kv.first << " " << kv.second << "\n";
    fout.flush();
    fout.close();
}

// ── registerNewNode ───────────────────────────────────────────────────────────
bool RegistryManager::registerNewNode(int id, const std::string& password) {
    std::lock_guard<std::mutex> lock(mtx);
    if (nodePasswords.count(id))
        return false;   // already registered
    nodePasswords[id] = password;
    saveToFile();
    return true;
}

// ── authenticateNode ──────────────────────────────────────────────────────────
std::string RegistryManager::authenticateNode(int id, const std::string& password) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = nodePasswords.find(id);
    if (it == nodePasswords.end())
        return "NOT_FOUND";
    if (it->second != password)
        return "WRONG_PASSWORD";
    return "OK";
}

// ── removeClient ──────────────────────────────────────────────────────────────
void RegistryManager::removeClient(int id) {
    std::lock_guard<std::mutex> lock(mtx);
    nodePasswords.erase(id);
    saveToFile();
}

// ── isClientRegistered ────────────────────────────────────────────────────────
bool RegistryManager::isClientRegistered(int id) const {
    std::lock_guard<std::mutex> lock(mtx);
    return nodePasswords.count(id) > 0;
}

std::vector<int> RegistryManager::getClientDetails() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<int> ids;
    for (auto& kv : nodePasswords)
        ids.push_back(kv.first);
    return ids;
}
