#include <MeshLink.h>

MeshLink mesh;

void onMeshMessage(const uint8_t* senderMac, const char* payload, size_t len) {
    char macStr[18];
    mesh.formatMacString(senderMac, macStr, sizeof(macStr));
    Serial.print(F("RX from "));
    Serial.print(macStr);
    Serial.print(F(" ("));
    Serial.print(len);
    Serial.print(F("B): "));
    Serial.println(payload);
}

void setup() {
    Serial.begin(115200);
    while (!Serial);

    mesh.begin();
    mesh.onMessage(onMeshMessage);

    uint8_t targetMac[6];
    if (mesh.parseMacString("24:6F:28:AA:BB:CC", targetMac)) {
        mesh.setTargetMac(targetMac);
    }
    mesh.setTargetEndpoint("192.168.1.50", 8080);

    uint8_t selfMac[6];
    char selfMacStr[18];
    mesh.getMacAddress(selfMac);
    mesh.formatMacString(selfMac, selfMacStr, sizeof(selfMacStr));

    Serial.print(F("MeshLink Node Ready. MAC: "));
    Serial.println(selfMacStr);
    mesh.send("HELLO_MESH");
}

void loop() {
    mesh.update();
}
