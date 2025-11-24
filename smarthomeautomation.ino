
#include <WiFi.h>
#include <FirebaseESP32.h>
#include "DHT.h"

// ✅ Wi-Fi Credentials
#define WIFI_SSID "project"
#define WIFI_PASSWORD "1234567890"

// ✅ Firebase Configuration
#define FIREBASE_HOST "https://smartclassromm-41c03-default-rtdb.firebaseio.com/"
#define FIREBASE_AUTH "l8RBxljHSlbSErp1CAWOSmtpXB6GJQV1fUcBOVD5"

// ✅ Firebase Setup
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// ✅ DHT11 Sensor Setup
#define DHTPIN 14
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ✅ Gas Sensor on Analog-Capable Pin
#define GAS 35  // ADC pin (e.g., GPIO36)

#define Relay1 15
#define Relay2 2
#define Relay3 4
#define Relay4 32
#define Relay5 22
#define Relay6 21
#define Relay7 5
#define Relay8 18

String RelayStatus1 = "0";
String RelayStatus2 = "0";
String RelayStatus3 = "0";
String RelayStatus4 = "0";
String RelayStatus5 = "0";
String RelayStatus6 = "0";
String RelayStatus7 = "0";
String RelayStatus8 = "0";



// ✅ Custom Serial TX/RX for communication to Arduino
#define TXD1 17  // ESP32 TX to Arduino RX
#define RXD1 16  // (Optional, only if two-way communication needed)

void setup() {
  // ✅ Start Serial for Debugging
  Serial.begin(115200);
  while (!Serial) {
    ;  // wait for serial port to connect. Needed for native USB
  }

  // ✅ Start Serial1 for communication with Arduino
  Serial1.begin(9600, SERIAL_8N1, RXD1, TXD1);  // 9600 baud, RX = 16, TX = 17

  // ✅ Start DHT Sensor
  dht.begin();

  // ✅ Configure Gas Sensor Pin
  pinMode(GAS, INPUT);

      // ✅ Pin Setup
    pinMode(Relay1, OUTPUT);
    pinMode(Relay2, OUTPUT);
    pinMode(Relay3, OUTPUT);
    pinMode(Relay4, OUTPUT);
    pinMode(Relay5, OUTPUT);
    pinMode(Relay6, OUTPUT);
    pinMode(Relay7, OUTPUT);
    pinMode(Relay8, OUTPUT);

    // ✅ Initialize Sensors
    digitalWrite(Relay1, HIGH);
    digitalWrite(Relay2, HIGH);
    digitalWrite(Relay3, HIGH);
    digitalWrite(Relay4, HIGH);
    digitalWrite(Relay5, HIGH);
    digitalWrite(Relay6, HIGH);
    digitalWrite(Relay7, HIGH);
    digitalWrite(Relay8, HIGH);

  // ✅ Connect to Wi-Fi
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connected to Wi-Fi");

  // ✅ Setup Firebase
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  Serial.println("✅ Firebase connected");
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  int gas_value = analogRead(GAS);  // Analog value (0-4095)

  // ✅ Display and Send to Arduino
  if (!isnan(humidity) && !isnan(temperature)) {
    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print(" °C | Hum: ");
    Serial.print(humidity);
    Serial.print(" % | Gas: ");
    Serial.println(gas_value);

    // ✅ Send data to Arduino over Serial1
    Serial1.print("T:");
    Serial1.print(temperature);
    Serial1.print(",H:");
    Serial1.print(humidity);
    Serial1.print(",G:");
    Serial1.println(gas_value);  // Send newline for easy parsing

    // ✅ Upload to Firebase
    Firebase.setFloat(fbdo, "/auto/temperature", temperature);
    Firebase.setFloat(fbdo, "/auto/humidity", humidity);
    Firebase.setInt(fbdo, "/auto/gas", gas_value);
  } else {
    Serial.println("❌ Failed to read from DHT sensor");
  }
// ✅ Read RELAY1 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus1")) {
        RelayStatus1 = fbdo.stringData();
      
    }

        // ✅ Firebase-Based Control
    if (RelayStatus1 == "1") {
        digitalWrite(Relay1, LOW);
      
    } else if (RelayStatus1 == "0" ) {
        digitalWrite(Relay1, HIGH);
      
    }
    // ✅ Read RELAY2 from Firebase

        if (Firebase.getString(fbdo, "/auto/RelayStatus2")) {
        RelayStatus2 = fbdo.stringData();
      
    }

        // ✅ Firebase-Based Control
    if (RelayStatus2 == "1") {
        digitalWrite(Relay2, LOW);
      
    } else if (RelayStatus2 == "0" ) {
        digitalWrite(Relay2, HIGH);
      
    }  
    
    //✅ Read RELAY3 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus3")) {
        RelayStatus3 = fbdo.stringData();
     
    }

        // ✅ Firebase-Based Control
    if (RelayStatus3 == "1") {
        digitalWrite(Relay3, LOW);
       
    } else if (RelayStatus3 == "0" ) {
        digitalWrite(Relay3, HIGH);
      
    }
    //✅ Read RELAY4 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus4")) {
        RelayStatus4 = fbdo.stringData();
   
    }

        // ✅ Firebase-Based Control
    if (RelayStatus4 == "1") {
        digitalWrite(Relay4, LOW);
        
    } else if (RelayStatus4 == "0" ) {
        digitalWrite(Relay4, HIGH);
        
    }

        //✅ Read RELAY5 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus5")) {
        RelayStatus5 = fbdo.stringData();
        
    }

        // ✅ Firebase-Based Control
    if (RelayStatus5 == "1") {
        digitalWrite(Relay5, LOW);
      
    } else if (RelayStatus5 == "0" ) {
        digitalWrite(Relay5, HIGH);
       
    }


        //✅ Read RELAY6 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus6")) {
        RelayStatus6 = fbdo.stringData();
    
    }

        // ✅ Firebase-Based Control
    if (RelayStatus6 == "1") {
        digitalWrite(Relay6, LOW);
    } else if (RelayStatus6 == "0" ) {
        digitalWrite(Relay6, HIGH);
      
    }

        //✅ Read RELAY7 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus7")) {
        RelayStatus7 = fbdo.stringData();
       
    }

        // ✅ Firebase-Based Control
    if (RelayStatus7 == "1") {
        digitalWrite(Relay7, LOW);
    } else if (RelayStatus7 == "0" ) {
        digitalWrite(Relay7, HIGH);
        
    }

        //✅ Read RELAY8 from Firebase
    if (Firebase.getString(fbdo, "/auto/RelayStatus8")) {
        RelayStatus8 = fbdo.stringData();
    
    }

        // ✅ Firebase-Based Control
    if (RelayStatus8 == "1") {
        digitalWrite(Relay8, LOW);
    } else if (RelayStatus8 == "0" ) {
        digitalWrite(Relay8, HIGH);
        
    }

    

  delay(1000);  // 1-second delay between readings
}


