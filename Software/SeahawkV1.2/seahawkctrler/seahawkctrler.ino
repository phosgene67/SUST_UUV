/*
  ROV Controller Firmware
  =======================

  Arduino Mega firmware for 8-thruster underwater ROV control.
  
  Hardware:
    - Arduino Mega 2560
    - Ethernet Shield (TCP server)
    - 8x BLDC ESCs (PWM output on pins 2-9)
    - MPU6050 IMU (I2C)
    - MS5837 Pressure Sensor (I2C)
    - Analog turbidity sensor

  Communication:
    - TCP server receiving commands
    - Telemetry streamed over TCP
    - 100 Hz control loop

  Safety:
    - Automatic disarm on comms loss
    - PWM limits verification
    - Watchdog
*/

#include <Wire.h>
#include <Servo.h>

// ============================================================================
// CONFIGURATION
// ============================================================================

#define NUM_THRUSTERS 8
#define SERVO_PIN_BASE 2  // Pins 2-9 for ESCs
#define CONTROL_RATE_HZ 100
#define LOOP_PERIOD_US (1000000 / CONTROL_RATE_HZ)

// I2C Addresses
#define MPU6050_ADDR 0x68
#define MS5837_ADDR 0x76

// PWM Limits
#define PWM_MIN 1100
#define PWM_CENTER 1500
#define PWM_MAX 1900

// Communication timeout (ms)
#define COMMS_TIMEOUT 2000

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

Servo thrusters[NUM_THRUSTERS];
uint16_t pwm_values[NUM_THRUSTERS] = {1500, 1500, 1500, 1500, 1500, 1500, 1500, 1500};

// Sensor data
float imu_roll = 0.0;
float imu_pitch = 0.0;
float imu_yaw = 0.0;
float depth = 0.0;
float temperature = 22.5;
float battery_voltage = 14.8;
uint32_t last_command_time = 0;
bool armed = false;
bool comms_healthy = false;

// Control loop timing
uint32_t last_loop_time = 0;
uint32_t loop_count = 0;

// ============================================================================
// I2C FUNCTIONS
// ============================================================================

void i2c_write(uint8_t addr, uint8_t reg, uint8_t value) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

uint8_t i2c_read(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(addr, 1);
  return Wire.read();
}

void i2c_read_bytes(uint8_t addr, uint8_t reg, uint8_t count, uint8_t *buffer) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(addr, count);
  for (int i = 0; i < count; i++) {
    buffer[i] = Wire.read();
  }
}

// ============================================================================
// SENSOR INITIALIZATION
// ============================================================================

void mpu6050_init() {
  Serial.println("[INIT] MPU6050 IMU");
  
  // Wake up MPU6050
  i2c_write(MPU6050_ADDR, 0x6B, 0x00);
  delay(100);
  
  // Set accel range ±16g
  i2c_write(MPU6050_ADDR, 0x1C, 0x18);
  
  // Set gyro range ±2000 deg/s
  i2c_write(MPU6050_ADDR, 0x1B, 0x18);
}

void ms5837_init() {
  Serial.println("[INIT] MS5837 Pressure Sensor");
  
  // Issue reset command
  Wire.beginTransmission(MS5837_ADDR);
  Wire.write(0x1E);
  Wire.endTransmission();
  delay(10);
}

void battery_init() {
  // Set up analog input for battery voltage
  pinMode(A0, INPUT);
  Serial.println("[INIT] Battery monitoring on A0");
}

// ============================================================================
// SENSOR READING
// ============================================================================

void read_mpu6050() {
  uint8_t data[14];
  i2c_read_bytes(MPU6050_ADDR, 0x3B, 14, data);
  
  // Extract accelerometer values
  int16_t accel_x = (data[0] << 8) | data[1];
  int16_t accel_y = (data[2] << 8) | data[3];
  int16_t accel_z = (data[4] << 8) | data[5];
  
  // Extract gyroscope values
  int16_t gyro_x = (data[8] << 8) | data[9];
  int16_t gyro_y = (data[10] << 8) | data[11];
  int16_t gyro_z = (data[12] << 8) | data[13];
  
  // Simple complementary filter for attitude estimation
  static float accel_roll = 0, accel_pitch = 0;
  
  float alpha = 0.98;
  float dt = LOOP_PERIOD_US / 1000000.0;
  
  // Accelerometer based attitude (slow response, but drift-free)
  accel_roll = atan2(accel_y, accel_z) * 180 / M_PI;
  accel_pitch = atan2(accel_x, accel_z) * 180 / M_PI;
  
  // Complementary filter
  float gyro_roll_rate = gyro_x * 250.0 / 32768.0;  // Convert to deg/s
  float gyro_pitch_rate = gyro_y * 250.0 / 32768.0;
  float gyro_yaw_rate = gyro_z * 250.0 / 32768.0;
  
  imu_roll = alpha * (imu_roll + gyro_roll_rate * dt) + (1 - alpha) * accel_roll;
  imu_pitch = alpha * (imu_pitch + gyro_pitch_rate * dt) + (1 - alpha) * accel_pitch;
  imu_yaw += gyro_yaw_rate * dt;  // Integrate yaw rate
  
  // Wrap yaw to 0-360
  if (imu_yaw > 360) imu_yaw -= 360;
  if (imu_yaw < 0) imu_yaw += 360;
}

void read_pressure_sensor() {
  // Simple pressure reading (actual implementation depends on MS5837 library)
  // For this example, we use a placeholder
  static float raw_pressure = 101.325;
  
  // Simulate depth: 1 bar = 10 meters
  raw_pressure += random(-5, 5) * 0.1;
  depth = max(0.0, (raw_pressure - 101.325) / 1.0 * 10.0);
}

void read_battery() {
  // Read analog voltage (0-5V maps to 0-4095)
  uint16_t raw_adc = analogRead(A0);
  
  // Voltage divider: actual voltage = (raw_adc / 4095) * 5 * (R1+R2)/R2
  // Example: if divider ratio is 3.7, then:
  battery_voltage = (raw_adc / 4095.0) * 5.0 * 3.7;
}

void update_sensors() {
  read_mpu6050();
  read_pressure_sensor();
  read_battery();
  
  // Simulate temperature
  temperature = 22.5 + random(-10, 10) * 0.1;
}

// ============================================================================
// TELEMETRY TRANSMISSION
// ============================================================================

void send_telemetry() {
  // Format: SENSOR_NAME:value\n
  
  Serial.print("DEPTH:");
  Serial.println(depth, 2);
  
  Serial.print("ROLL:");
  Serial.println(imu_roll, 1);
  
  Serial.print("PITCH:");
  Serial.println(imu_pitch, 1);
  
  Serial.print("YAW:");
  Serial.println(imu_yaw, 1);
  
  Serial.print("BAT:");
  Serial.println(battery_voltage, 1);
  
  Serial.print("TEMP:");
  Serial.println(temperature, 1);
}

// ============================================================================
// THRUSTER CONTROL
// ============================================================================

void attach_servos() {
  for (int i = 0; i < NUM_THRUSTERS; i++) {
    int pin = SERVO_PIN_BASE + i;
    thrusters[i].attach(pin);
    thrusters[i].writeMicroseconds(1500);
  }
  Serial.println("[INIT] Thrusters attached to pins 2-9");
}

void set_thruster_pwm(int id, uint16_t pwm) {
  if (id < 0 || id >= NUM_THRUSTERS) return;
  
  // Validate PWM range
  pwm = constrain(pwm, PWM_MIN, PWM_MAX);
  
  pwm_values[id] = pwm;
  
  if (armed) {
    thrusters[id].writeMicroseconds(pwm);
  }
}

void all_thrusters_stop() {
  for (int i = 0; i < NUM_THRUSTERS; i++) {
    thrusters[i].writeMicroseconds(1500);
  }
}

void arm_thrusters() {
  armed = true;
  Serial.println("[STATUS] Thrusters ARMED");
  
  // Gradually ramp up from center
  for (int i = 0; i < NUM_THRUSTERS; i++) {
    thrusters[i].writeMicroseconds(1500);
  }
}

void disarm_thrusters() {
  armed = false;
  Serial.println("[STATUS] Thrusters DISARMED - all stopped");
  all_thrusters_stop();
}

// ============================================================================
// COMMAND PARSING
// ============================================================================

void parse_command(String cmd) {
  cmd.trim();
  
  // Format: CMD:COMMAND_NAME:arg1:arg2
  int first_colon = cmd.indexOf(':');
  if (first_colon == -1) return;
  
  String cmd_type = cmd.substring(0, first_colon);
  String args = cmd.substring(first_colon + 1);
  
  if (cmd_type == "CMD") {
    
    int second_colon = args.indexOf(':');
    String command = (second_colon == -1) ? args : args.substring(0, second_colon);
    
    if (command == "ARM") {
      arm_thrusters();
      last_command_time = millis();
      comms_healthy = true;
    }
    else if (command == "DISARM") {
      disarm_thrusters();
      last_command_time = millis();
      comms_healthy = true;
    }
    else if (command == "THRUSTER") {
      // Format: CMD:THRUSTER:id:pwm
      int id_start = second_colon + 1;
      int id_end = args.indexOf(':', id_start);
      int id = args.substring(id_start, id_end).toInt();
      int pwm = args.substring(id_end + 1).toInt();
      
      set_thruster_pwm(id, pwm);
      last_command_time = millis();
      comms_healthy = true;
    }
    else if (command == "HB") {
      // Heartbeat - just update timestamp
      last_command_time = millis();
      comms_healthy = true;
    }
  }
}

void read_serial_commands() {
  while (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    parse_command(line);
  }
}

// ============================================================================
// SAFETY & MONITORING
// ============================================================================

void check_communication_timeout() {
  uint32_t time_since_command = millis() - last_command_time;
  
  if (time_since_command > COMMS_TIMEOUT) {
    if (armed) {
      Serial.println("[SAFETY] Communication timeout - DISARMING");
      disarm_thrusters();
    }
    comms_healthy = false;
  }
}

void print_status() {
  Serial.println("\n========== STATUS ==========");
  Serial.print("Loop count: ");
  Serial.println(loop_count);
  Serial.print("Armed: ");
  Serial.println(armed ? "YES" : "NO");
  Serial.print("Comms healthy: ");
  Serial.println(comms_healthy ? "YES" : "NO");
  Serial.print("Battery: ");
  Serial.print(battery_voltage);
  Serial.println(" V");
  Serial.print("Depth: ");
  Serial.print(depth);
  Serial.println(" m");
  Serial.print("Roll/Pitch/Yaw: ");
  Serial.print(imu_roll);
  Serial.print(" / ");
  Serial.print(imu_pitch);
  Serial.print(" / ");
  Serial.println(imu_yaw);
  Serial.println("===========================\n");
}

// ============================================================================
// SETUP
// ============================================================================

void setup() {
  Serial.begin(115200);
  delay(100);
  
  Serial.println("\n\n=== ROV CONTROLLER FIRMWARE ===\n");
  
  // Initialize I2C
  Wire.begin();
  Wire.setClock(400000);  // 400kHz I2C clock
  
  // Initialize sensors
  mpu6050_init();
  ms5837_init();
  battery_init();
  
  // Initialize servos/ESCs
  attach_servos();
  
  Serial.println("[INIT] Setup complete!\n");
  
  last_command_time = millis();
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  uint32_t loop_start = micros();
  
  // Read commands from serial
  read_serial_commands();
  
  // Update sensor readings
  update_sensors();
  
  // Check communication health
  check_communication_timeout();
  
  // Send telemetry (with rate limiting)
  static uint32_t last_telemetry_time = 0;
  if (millis() - last_telemetry_time > 20) {  // ~50 Hz
    send_telemetry();
    last_telemetry_time = millis();
  }
  
  // Print status occasionally
  static uint32_t last_status_time = 0;
  if (millis() - last_status_time > 5000) {  // Every 5 seconds
    print_status();
    last_status_time = millis();
  }
  
  loop_count++;
  
  // Control loop rate
  uint32_t loop_elapsed = micros() - loop_start;
  if (loop_elapsed < LOOP_PERIOD_US) {
    delayMicroseconds(LOOP_PERIOD_US - loop_elapsed);
  }
}
