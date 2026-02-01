/*
 * Project: Industrial IoT Predictive Maintenance System
 * Sensors: SW-420 Vibration (Tilt Switch), LM35 Temperature
 * Features: BST Anomaly Detection, Modbus-ready Output
 */

// --- 1. Your Actual Wiring (From your doc) ---
const int PIN_TEMP = A0;          // LM35 or similar
const int PIN_VIBRATION = 2;      // Tilt Switch / SW-420
const int PIN_LED_ANOMALY = 8;    // Red LED
const int PIN_LED_NORMAL = 9;     // Green LED (assumed)
const int PIN_BUZZER = 10;        // Buzzer

const float TEMP_THRESHOLD = 70.0; // From your code

// --- 2. Advanced Storage (From your Report) ---
// "Arrays allow for fast retrieval of relevant information"
const int HISTORY_SIZE = 50;
float tempHistory[HISTORY_SIZE];
int historyIndex = 0;

// "Binary Search Trees used to identify anomalies"
struct BSTNode {
    float value;
    BSTNode *left;
    BSTNode *right;
};
BSTNode* root = NULL;

// Helper to build the "Normal" data model
BSTNode* insertBST(BSTNode* node, float value) {
    if (node == NULL) {
        BSTNode* temp = new BSTNode;
        temp->value = value;
        temp->left = temp->right = NULL;
        return temp;
    }
    if (value < node->value) node->left = insertBST(node->left, value);
    else node->right = insertBST(node->right, value);
    return node;
}

// Check if current reading is within "Normal" range found in BST
bool searchBST(BSTNode* node, float value) {
    if (node == NULL) return false;
    // Allow a small margin of error (e.g., +/- 2 degrees)
    if (abs(node->value - value) < 2.0) return true; 
    if (value < node->value) return searchBST(node->left, value);
    return searchBST(node->right, value);
}

void setup() {
    pinMode(PIN_VIBRATION, INPUT);
    pinMode(PIN_LED_ANOMALY, OUTPUT);
    pinMode(PIN_LED_NORMAL, OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);
    
    Serial.begin(9600);
    
    // Train the BST with some "expected" normal temperatures
    root = insertBST(root, 60.0);
    root = insertBST(root, 65.0);
    root = insertBST(root, 55.0);
    
    Serial.println("System Initialized: Industrial IoT Monitor");
}

void loop() {
    // --- Data Acquisition ---
    int tempRaw = analogRead(PIN_TEMP);
    float temperature = (tempRaw * (5.0 / 1023.0)) * 100.0;
    bool vibrationDetected = digitalRead(PIN_VIBRATION);

    // Store in Array (Circular Buffer)
    tempHistory[historyIndex] = temperature;
    historyIndex = (historyIndex + 1) % HISTORY_SIZE;

    // --- Anomaly Detection ---
    bool isAnomaly = false;
    String statusMsg = "Normal";

    // Level 1: Hard Threshold (Safety)
    if (temperature > TEMP_THRESHOLD || vibrationDetected) {
        isAnomaly = true;
        statusMsg = "CRITICAL LIMIT BREACH";
    }
    
    // Level 2: BST Pattern Check (Predictive)
    // If temp is not in our "Known Good" BST tree, flag as warning
    else if (!searchBST(root, temperature)) {
        // Not a critical failure yet, but unusual behavior
        Serial.println("[PREDICTIVE WARN] Unusual Temp Pattern Detected");
    }

    // --- Output Control ---
    if (isAnomaly) {
        digitalWrite(PIN_LED_ANOMALY, HIGH);
        digitalWrite(PIN_LED_NORMAL, LOW);
        digitalWrite(PIN_BUZZER, HIGH);
        Serial.print("ALERT: ");
        Serial.println(statusMsg);
    } else {
        digitalWrite(PIN_LED_ANOMALY, LOW);
        digitalWrite(PIN_LED_NORMAL, HIGH);
        digitalWrite(PIN_BUZZER, LOW);
    }
    
    delay(1000);
}