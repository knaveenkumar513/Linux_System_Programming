#ifndef REGISTRY_MANAGER_H
#define REGISTRY_MANAGER_H

// CPEE_FR_03 : Real-time registry of all active nodes and enforcement states
// CPEE_FR_05 : Thread-safe — all accesses protected by mutex
//
// FIX: Uses absolute path resolved from /proc/self/exe so registry.dat
//      always lands in <project>/data/ regardless of CWD.

#include <vector>
#include <map>
#include <mutex>
#include <string>

class RegistryManager {
public:
    RegistryManager();

    void loadFromFile();
    void saveToFile() const;

    // First-time enrolment: adds the node with its password.
    // Returns true  → enrolled successfully
    // Returns false → already enrolled (duplicate registration)
    bool registerNewNode(int id, const std::string& password);

    // Subsequent-connect authentication: checks id AND password.
    // Returns "OK" / "NOT_FOUND" / "WRONG_PASSWORD"
    std::string authenticateNode(int id, const std::string& password) const;

    void removeClient(int id);
    bool isClientRegistered(int id) const;
    std::vector<int> getClientDetails() const;

private:
    // Resolves <exe_dir>/../data/registry.dat (absolute, CWD-independent)
    static std::string resolveRegistryPath();

    std::map<int, std::string> nodePasswords;   // nodeId → password
    mutable std::mutex         mtx;
    std::string                registryPath;    // cached absolute path
};

#endif // REGISTRY_MANAGER_H
