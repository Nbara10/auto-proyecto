// Definición de pines
int STBY=7;
int PWMB=9;
int BIN1=10;
int BIN2=11;
int BN=15;
int BB=16;

// Definición de variables
int estadoMotor = LOW;
int sentidoGiro = HIGH;

void setup() {
    pinMode(BIN2,OUTPUT);//bin2
    pinMode(BIN1,OUTPUT);//bin1
    pinMode(PWMB,OUTPUT);//pwmb
    pinMode(STBY,OUTPUT);//stby
    pinMode(BN,INPUT);// boton para negro
    pinMode(BB,INPUT);// boton para blanco
    }  

void loop() {
  identificarEstadoMotorM2();
  identificarSentidoGiroM2();

  int velocidadActual = obtenerVelocidadM2();

  if (estadoMotor == HIGH) {
    if (sentidoGiro == HIGH) {
      moverMotorHorarioM2(velocidadActual);
    } else {
      moverMotorAntihorarioM2(velocidadActual);
    }
  } else {
    detenerMotorM2();
  }
}

void detenerMotorM2(){
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 0);
    }

void moverMotorHorarioM2(int velocidad){
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, velocidad);
}

void moverMotorAntihorarioM2(int velocidad){
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, velocidad);
}

void obtenerVelocidadM2(){
  int lectura = analogRead(PWMB); // Lee el valor del potenciómetro (0–1023)
  velocidadActual = lectura / 4; // 0–255
return velocidadActual;
}

void identificarEstadoMotorM2(){
  if(digitalRead(BN) == HIGH || digitalRead(BB) == HIGH){
    estadoMotor = HIGH;
  }
  if(digitalRead(BB) == LOW && digitalRead(BN) == LOW){
    estadoMotor = LOW;
  }
  return estadoMotor;
}

void identificarSentidoGiroM2(){
  if(digitalRead(BIN1)==HIGH && digitalRead(BIN2)==LOW){//horario
    sentidoGiro = HIGH;
  }
  if(digitalRead(BIN1)==LOW && digitalRead(BIN2)==HIGH){//antihorario
    sentidoGiro = LOW;
  }
  return sentidoGiro;
}
