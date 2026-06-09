// Definición de pines
int AIN1=5;
int AIN2=6;
int STBY=7;
int PWMA=8;
int PWMB=9;
int BIN1=10;
int BIN2=11;
int BN=15;
int BB=16;
int LN=13;
int LB=14;
int A0=S1;
int A1=S2;
int A2=S3;
int A3=S4;
int A4=S5;
int A5=S6;
int A6=S7;
int A7=S8;

void setup() {
    pinMode(BN,INPUT);// boton para negro
    pinMode(BB,INPUT);// boton para blanco
    pinMode(LN,OUTPUT);// led para negro
    pinMode(LB,OUTPUT);// led para blanco
    pinMode(BIN2,OUTPUT);//bin2
    pinMode(BIN1,OUTPUT);//bin1
    pinMode(PWMB,OUTPUT);//pwmb
    pinMode(PWMA,OUTPUT);//pwma
    pinMode(STBY,OUTPUT);//stby
    pinMode(AIN2,OUTPUT);//ain2
    pinMode(AIN1,OUTPUT);//ain1
    pinMode(A0,INPUT);//sensor 1
    pinMode(A1,INPUT);//sensor 2
    pinMode(A2,INPUT);//sensor 3
    pinMode(A3,INPUT);//sensor 4
    pinMode(A4,INPUT);//sensor 5
    pinMode(A5,INPUT);//sensor 6
    pinMode(A6,INPUT);//sensor 7
    pinMode(A7,INPUT);//sensor 8
}   

void loop() {
    int BN_value = digitalRead(BN);
    if (BN_value==HIGH){//ejecuta codigo leer linea negro
        digitalWrite(LN,HIGH);
        
    }
    int BB_value = digitalRead(BB);
    if (BB_value==HIGH){//ejecuta codigo leer linea blanco
        digitalWrite(LB,HIGH);
    }
}