#ifndef MESHLINK_H
#define MESHLINK_H

#include <Arduino.h>

#ifndef MESHLINK_MAX_PAYLOAD
#define MESHLINK_MAX_PAYLOAD 128
#endif

#ifndef MESHLINK_IP_LEN
#define MESHLINK_IP_LEN 16
#endif

struct MeshPeerTarget {
    uint8_t mac[6];
    char ip[MESHLINK_IP_LEN];
    uint16_t port;
    bool hasIp;
};

typedef void (*MeshMessageCallback)(const uint8_t* senderMac, const char* payload, size_t len);

class MeshLink {
public:
    MeshLink();
    bool begin();
    void update();

    void getMacAddress(uint8_t outMac[6]) const;
    void formatMacString(const uint8_t mac[6], char* outStr, size_t outLen) const;
    bool parseMacString(const char* macStr, uint8_t outMac[6]) const;

    bool setTargetMac(const uint8_t mac[6]);
    bool setTargetEndpoint(const char* ip, uint16_t port);
    void clearTargetEndpoint();

    bool send(const char* message);
    bool sendToMac(const uint8_t destMac[6], const char* message);
    void onMessage(MeshMessageCallback cb);

private:
    uint8_t localMac[6];
    MeshPeerTarget target;
    MeshMessageCallback callback;
    char rxBuffer[MESHLINK_MAX_PAYLOAD];
};

#endif
