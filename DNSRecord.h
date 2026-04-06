#ifndef DNSRECORD_H
#define DNSRECORD_H

#include <string>

struct DNSRecord {
    std::string domain;
    std::string ip;
    std::string type;
};

#endif
