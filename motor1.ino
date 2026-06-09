// Definición de pines
int AIN1=5;
int AIN2=6;
int STBY=7;
int PWMA=8;
int BN=15;
int BB=16;

// Definición de variables
int estadoMotor = LOW;
int sentidoGiro = HIGH;

void setup() {
    pinMode(PWMA,OUTPUT); // pwma
    pinMode(STBY,OUTPUT); // stby
    pinMode(AIN2,OUTPUT); // ain2
    pinMode(AIN1,OUTPUT); // ain1
    pinMode(BN,INPUT); // boton para negro
    pinMode(BB,INPUT); // boton para blanco
    } 

void loop() {
  identificarEstadoMotorM1();
  identificarSentidoGiroM1();

  int velocidadActual = obtenerVelocidadM1();

  if (estadoMotor == HIGH) {
    if (sentidoGiro == HIGH) {
      moverMotorHorarioM1(velocidadActual);
    } else {
      moverMotorAntihorarioM1(velocidadActual);
    }
  } else {
    detenerMotorM1();
  }
}

void detenerMotorM1(){
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);
}

void moverMotorHorarioM1(int velocidad){
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, velocidad);
}

void moverMotorAntihorarioM1(int velocidad){
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, velocidad);
}

void obtenerVelocidadM1(){
  int lectura = analogRead(PWMA); // Lee el valor del potenciómetro (0–1023)
  velocidadActual = lectura / 4; // 0–255
  return velocidadActual;
}

void identificarEstadoMotorM1(){
  if(digitalRead(BN) == HIGH || digitalRead(BB) == HIGH){
    estadoMotor = HIGH;
  }
  if(digitalRead(BB) == LOW && digitalRead(BN) == LOW){
    estadoMotor = LOW;
  }
  return estadoMotor;
}

void identificarSentidoGiroM1(){
  if(digitalRead(AIN1)==HIGH && digitalRead(AIN2)==LOW){//horario
    sentidoGiro = HIGH;
  }
  if(digitalRead(AIN1)==LOW && digitalRead(AIN2)==HIGH){//antihorario
    sentidoGiro = LOW;
  }
  return sentidoGiro;
}
