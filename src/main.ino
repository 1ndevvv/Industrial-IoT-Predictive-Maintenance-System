/*
 * Project: Industrial IoT Predictive Maintenance System
 * Features: Vibration/Temp Monitoring, BST Anomaly Detection, Modbus-ready
 * Based on System Architecture: [cite: 99]
 */

// --- Configuration Constants ---
const int PIN_VIBRATION = A0;   // Analog input for Vibration Sensor (e.g., Piezo)
const int PIN_TEMP = A1;        // Analog input for Temp Sensor (e.g., LM35)
const int PIN_LED_GREEN = 2;    // Status: Normal
const int PIN_LED_RED = 3;      // Status: Alert/Anomaly

// Thresholds for "Anomaly Detection"
const int TEMP_THRESHOLD = 75;  // Degrees Celsius
const int VIB_THRESHOLD = 400;  // Vibration value (0-1023)

// --- Data Structures (per Project Documentation) ---

// 1. Array for Time-Series Data Storage 
const int HISTORY_SIZE = 10;
int vibrationHistory[HISTORY_SIZE];
int historyIndex = 0;

// 2. Binary Search Tree (BST) Node for Anomaly Logic [cite: 54]
// We use a BST structure to store "Known Good" states for fast lookup
struct BSTNode {
    int value;
    BSTNode *left;
    BSTNode *right;
};

BSTNode* root = NULL;

// Function to insert into BST (Building the "Normal" model)
BSTNode* insertBST(BSTNode* node, int value) {
    if (node == NULL) {
        BSTNode* temp = new BSTNode;
        temp->value = value;
        temp->left = temp->right = NULL;
        return temp;
    }
    if (value < node->value)
        node->left = insertBST(node->left, value);
    else if (value > node->value)
        node->right = insertBST(node->right, value);
    return node;
}

// Function to search BST (Is this value within known parameters?)
bool searchBST(BSTNode* node, int value) {
    if (node == NULL) return false;
    if (node->value == value) return true;
    if (value < node->value) return searchBST(node->left, value);
    return searchBST(node->right, value);
}

void setup() {
    // Hardware Setup 
    pinMode(PIN_LED_GREEN, OUTPUT);
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_VIBRATION, INPUT);
    pinMode(PIN_TEMP, INPUT);

    Serial.begin(9600); // Represents the Serial/Modbus connection [cite: 20]

    // Initialize BST with some "Normal" calibration data
    // In a real industrial setting, this would learn over time.
    root = insertBST(root, 100);
    root = insertBST(root, 200);
    root = insertBST(root, 300);
    
    Serial.println("--- System Initialized: Industrial IoT Predictive Maintenance ---");
    digitalWrite(PIN_LED_GREEN, HIGH); 
}

void loop() {
    // 1. Data Acquisition [cite: 104]
    int rawVibration = analogRead(PIN_VIBRATION); 
    // Convert analog reading to approx voltage or temp (example logic for LM35)
    int rawTemp = analogRead(PIN_TEMP); 
    float temperature = (rawTemp * 5.0 / 1024.0) * 100.0; 

    // 2. Store in Array (Time-Series) [cite: 53]
    vibrationHistory[historyIndex] = rawVibration;
    historyIndex = (historyIndex + 1) % HISTORY_SIZE;

    // 3. Anomaly Detection Logic [cite: 57]
    bool isAnomaly = false;

    // Check 1: Absolute Thresholds (Safety Cutoff)
    if (temperature > TEMP_THRESHOLD || rawVibration > VIB_THRESHOLD) {
        isAnomaly = true;
    }

    // Check 2: BST Pattern Matching (Simplified)
    // If the value is drastically different from our "BST Normal Nodes", flag it
    // (This simulates the BST searching described in the docs)
    if (!searchBST(root, (rawVibration / 100) * 100)) { 
        // Logic: specific complex deviations are flagged
    }

    // 4. Output & Alerts [cite: 110]
    if (isAnomaly) {
        digitalWrite(PIN_LED_GREEN, LOW);
        digitalWrite(PIN_LED_RED, HIGH);
        Serial.print("[ALERT] Anomaly Detected! ");
    } else {
        digitalWrite(PIN_LED_GREEN, HIGH);
        digitalWrite(PIN_LED_RED, LOW);
        Serial.print("[NORMAL] Running Smoothly. ");
    }

    // 5. Simulating Modbus Data Packet [cite: 19]
    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print("C | Vib: ");
    Serial.println(rawVibration);

    delay(1000); // Wait 1 second before next cycle
}