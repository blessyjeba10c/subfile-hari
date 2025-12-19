#include "WalkieTalkie.h"
#include "managers/DisplayManager.h"
#include "managers/KeyboardManager.h"
#include "managers/GPSManager.h"
#include "managers/GSMManager.h"
#include "managers/LoRaManager.h"
#include "commands/LoRaCommands.h"
#include "commands/GSMCommands.h"

void setup() {
    Serial.begin(115200); // Debugging
    SerialBT.begin("HariSystem");
    SerialBT.println("\n=== System Booting ===");

    // Initialize Display (I2C)
    initializeDisplay();
    SerialBT.println("Display initialized");

    // Initialize Keyboard (I2C)
    initializeKeyboard();
    SerialBT.println("Keyboard initialized");

    // Initialize GPS (Serial0)
    initializeGPS();
    SerialBT.println("GPS initialized");

    // Initialize LoRa
    initializeLoRa();
    SerialBT.println("LoRa initialized");

    // Initialize GSM
    Serial1.begin(9600, SERIAL_8N1, GSM_RX_PIN, GSM_TX_PIN);
    initializeGSM();
    SerialBT.println("GSM initialized");
}

void loop() {
    // Handle Bluetooth commands for control
    if (SerialBT.available()) {
        String command = SerialBT.readStringUntil('\n');
        command.trim();
        if (command.equalsIgnoreCase("LORA")) {
            SerialBT.println("[LORA] Initiating LoRa communication...");
            sendLoRaMessage("Hello from LoRa!");
        } else if (command.equalsIgnoreCase("GSM")) {
            SerialBT.println("[GSM] Initiating GSM communication...");
            sendGSMFallbackSMS(gsmState.phoneNumber, "Hello from GSM!");
        } else if (command.equalsIgnoreCase("STATUS")) {
            // Show GPS and GSM fix status
            String statusMsg = "[STATUS] ";
            statusMsg += "GPS: ";
            if (gpsState.valid) {
                statusMsg += "FIXED (" + String(gpsState.latitude, 6) + ", " + String(gpsState.longitude, 6) + ")";
            } else {
                statusMsg += "NO FIX";
            }
            statusMsg += ", GSM: ";
            if (gsmState.initialized && gsmState.networkRegistered) {
                statusMsg += "REGISTERED (" + gsmState.operatorName + ")";
            } else if (gsmState.initialized) {
                statusMsg += "NOT REGISTERED";
            } else {
                statusMsg += "NOT INITIALIZED";
            }
            SerialBT.println(statusMsg);
        } else {
            SerialBT.println("Unknown command. Type 'LORA', 'GSM', or 'STATUS'.");
        }
    }

    // Read GPS data and reflect on Bluetooth
    if (gpsState.valid) {
        String gpsInfo = "GPS: ";
        gpsInfo += String(gpsState.latitude, 6) + ", ";
        gpsInfo += String(gpsState.longitude, 6);
        SerialBT.println(gpsInfo);
    }

    delay(2000); // Main loop delay
}
