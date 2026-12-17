#include "MeshLink.h"
#include <stdio.h>
#include <string.h>

MeshLink::MeshLink() : callback(nullptr) {
    memset(localMac, 0, sizeof(localMac));
    memset(&target, 0, sizeof(target));
    memset(rxBuffer, 0, sizeof(rxBuffer));
}

bool MeshLink::begin() {
    localMac[0] = 0x24;
    localMac[1] = 0x6F;
    localMac[2] = 0x28;
    localMac[3] = 0xA1;
    localMac[4] = 0xB2;
    localMac[5] = 0xC3;
    return true;
}

void MeshLink::update() {
    if (Serial.available() > 0) {
        size_t len = Serial.readBytesUntil('\n', rxBuffer, MESHLINK_MAX_PAYLOAD - 1);
        rxBuffer[len] = '\0';
        if (len > 0 && rxBuffer[len - 1] == '\r') {
            rxBuffer[--len] = '\0';
        }
        if (len > 0 && callback != nullptr) {
            callback(target.mac, rxBuffer, len);
        }
    }
}

void MeshLink::getMacAddress(uint8_t outMac[6]) const {
    if (!outMac) return;
    memcpy(outMac, localMac, 6);
}

void MeshLink::formatMacString(const uint8_t mac[6], char* outStr, size_t outLen) const {
    if (!mac || !outStr || outLen < 18) return;
    snprintf(outStr, outLen, "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

bool MeshLink::parseMacString(const char* macStr, uint8_t outMac[6]) const {
    if (!macStr || !outMac) return false;
    unsigned int bytes[6];
    int parsed = sscanf(macStr, "%02x:%02x:%02x:%02x:%02x:%02x",
                        &bytes[0], &bytes[1], &bytes[2], &bytes[3], &bytes[4], &bytes[5]);
    if (parsed != 6) return false;
    for (int i = 0; i < 6; i++) {
        outMac[i] = static_cast<uint8_t>(bytes[i] & 0xFF);
    }
    return true;
}

bool MeshLink::setTargetMac(const uint8_t mac[6]) {
    if (!mac) return false;
    memcpy(target.mac, mac, 6);
    return true;
}

bool MeshLink::setTargetEndpoint(const char* ip, uint16_t port) {
    if (!ip || strlen(ip) == 0 || strlen(ip) >= MESHLINK_IP_LEN || port == 0) return false;
    strncpy(target.ip, ip, MESHLINK_IP_LEN - 1);
    target.ip[MESHLINK_IP_LEN - 1] = '\0';
    target.port = port;
    target.hasIp = true;
    return true;
}

void MeshLink::clearTargetEndpoint() {
    target.ip[0] = '\0';
    target.port = 0;
    target.hasIp = false;
}

bool MeshLink::send(const char* message) {
    return sendToMac(target.mac, message);
}

bool MeshLink::sendToMac(const uint8_t destMac[6], const char* message) {
    if (!destMac || !message) return false;
    char macBuf[18];
    formatMacString(destMac, macBuf, sizeof(macBuf));
    Serial.print(F("TX -> MAC "));
    Serial.print(macBuf);
    if (target.hasIp) {
        Serial.print(F(" [IP "));
        Serial.print(target.ip);
        Serial.print(F(":"));
        Serial.print(target.port);
        Serial.print(F("]"));
    }
    Serial.print(F(": "));
    Serial.println(message);
    return true;
}

void MeshLink::onMessage(MeshMessageCallback cb) {
    callback = cb;
}
