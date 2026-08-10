#define PIN_STBY      7

// Motor Izquierdo (M1)
#define MOTOR_IZQ_PWM 4   // PWMA
#define MOTOR_IZQ_A   6   // AI1
#define MOTOR_IZQ_B   5   // AI2
// Motor Derecho (M2)
 
#define MOTOR_DER_PWM 10  // PWMB
#define MOTOR_DER_A   8   // BI1
#define MOTOR_DER_B   9   // BI2
 
// LED de Software (D2)
#define LED  11  
#define SENSOR_COUNT  8

// Velocidades
#define VEL_RECTA 0
#define VEL_CURVA 255

// PID
#define KP 20
#define KD 3


const byte sensorPins[SENSOR_COUNT] = { A0, A1, A2, A3, A4, A5, A6, A7 };

const int sensorWeights[SENSOR_COUNT] = { -100, -70, -40, -10, 10, 40, 70, 100 };
int sensores[SENSOR_COUNT];
int linea[SENSOR_COUNT];
int error, ultimoError, derivada, correccion;
int velIzq, velDer;

// FUNCIONES DE MOTORES
void motorIzq(int vel) {
  vel = constrain(vel, -255, 255);
  if (vel >= 0) {
    digitalWrite(MOTOR_IZQ_A, LOW);
    digitalWrite(MOTOR_IZQ_B, HIGH);
    analogWrite(MOTOR_IZQ_PWM, vel);
  } else {
    digitalWrite(MOTOR_IZQ_A, HIGH);
    digitalWrite(MOTOR_IZQ_B, LOW);
    analogWrite(MOTOR_IZQ_PWM, -vel);
  }
}

void motorDer(int vel) {
  vel = constrain(vel, -255, 255);
  if (vel >= 0) {
    digitalWrite(MOTOR_DER_A, LOW);
    digitalWrite(MOTOR_DER_B, HIGH);
    analogWrite(MOTOR_DER_PWM, vel);
  }
  else {
    digitalWrite(MOTOR_DER_A, HIGH);
    digitalWrite(MOTOR_DER_B, LOW);
    analogWrite(MOTOR_DER_PWM, -vel);
  }
}

void setup() {

  Serial.begin(9600);
  // Configuración de salidas
  pinMode(PIN_STBY, OUTPUT);
  pinMode(MOTOR_IZQ_PWM, OUTPUT);
  pinMode(MOTOR_IZQ_A, OUTPUT);
  pinMode(MOTOR_IZQ_B, OUTPUT);
  pinMode(MOTOR_DER_PWM, OUTPUT);
  pinMode(MOTOR_DER_A, OUTPUT);
  pinMode(MOTOR_DER_B, OUTPUT);
 
  // Habilitar Driver
  digitalWrite(PIN_STBY, HIGH);

  // inicio el LED
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);
  Serial.println("listo");
}
void loop() {
  long suma = 0;
  long ponderado = 0;
  for (byte i = 0; i < SENSOR_COUNT; i++) {
    sensores[i] = analogRead(sensorPins[i]);
    linea[i] = 1023 - sensores[i]; // Invierte la lectura línea negra
    if (linea[i] < 30) linea[i] = 0;
    suma += linea[i];
    ponderado += (long)linea[i] * sensorWeights[i];
  }
 
  if (suma < 80) {
    motorIzq(VEL_RECTA);
    motorDer(VEL_RECTA);
    delay(6);
    return;
  }
 
  error = ponderado / suma;
  // Zona muerta en el centro evitar micro-oscilaciones/ temblores
  if (abs(error) < 10) error = 0;
  derivada = error - ultimoError;
  ultimoError = error;
  correccion = (KP * error + KD * derivada);
 
  velIzq = VEL_RECTA + correccion;
  velDer = VEL_RECTA - correccion;
  // 6. Enviar potencias acotadas a los motores
  motorIzq(velIzq);
  motorDer(velDer);
  delay(5);
} 