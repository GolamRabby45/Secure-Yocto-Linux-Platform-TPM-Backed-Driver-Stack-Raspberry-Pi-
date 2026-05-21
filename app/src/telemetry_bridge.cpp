#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

static int connect_tcp(const std::string& host, const std::string& port)
{
    struct addrinfo hints = {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo* result = nullptr;
    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &result) != 0) {
        return -1;
    }

    int sock = -1;
    for (struct addrinfo* rp = result; rp != nullptr; rp = rp->ai_next) {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock < 0) {
            continue;
        }
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) {
            break;
        }
        close(sock);
        sock = -1;
    }

    freeaddrinfo(result);
    return sock;
}

int main(int argc, char** argv)
{
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <csv-file> <host> <port>" << std::endl;
        return 2;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open input file: " << argv[1] << std::endl;
        return 1;
    }

    int sock = connect_tcp(argv[2], argv[3]);
    if (sock < 0) {
        std::cerr << "failed to connect to " << argv[2] << ":" << argv[3] << std::endl;
        return 1;
    }

    std::string line;
    std::getline(in, line); // skip csv header

    while (std::getline(in, line)) {
        std::stringstream payload;
        payload << "{\"source\":\"secureio\",\"sample\":\"" << line << "\"}\n";
        const std::string msg = payload.str();
        if (send(sock, msg.c_str(), msg.size(), 0) < 0) {
            std::cerr << "send failed" << std::endl;
            close(sock);
            return 1;
        }
    }

    close(sock);
    return 0;
}
