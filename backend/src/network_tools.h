#include <string>
#include <vector>

struct PortResult {
    int port;
    bool isOpen;
    std::string service;
};

struct DnsResult {
    std::string type;
    std::string value;
};

struct Connection {
    std::string src;
    std::string dest;
    std::string protocol;
    int length;
};

class NetworkTools {
public:
    static std::vector<PortResult> scanPorts(const std::string& host, int startPort, int endPort);
    static std::vector<DnsResult> resolveDns(const std::string& host);
    static std::string whois(const std::string& host);
    static std::vector<Connection> getActiveConnections();
    static std::vector<std::string> traceroute(const std::string& host);
};
