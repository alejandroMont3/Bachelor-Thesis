//#include <TimerFive.h>

#include <ArduinoRS485.h> // ArduinoModbus depends on the ArduinoRS485 library
#include <ArduinoModbus.h>


const int DO1 = 6;   const int DO2 = 7;
const int DO3 = 8;   const int DO4 = 9;
const int DO5 = 10;   const int DO6 = 11;
const int DO7 = 12;   const int DO8 = 13;
const int DO9 = 16;   const int DO10 = 17;
const int DO11 = 18;  const int DO12 = 19;

const int DI1 = 21;   const int DI2 = 23;
const int DI3 = 25;   const int DI4 = 27;
const int DI5 = 29;   const int DI6 = 31;
const int DI7 = 30;   const int DI8 = 28;
const int DI9 = 26;   const int DI10 = 24;
const int DI11 = 22;  const int DI12 = 20;

bool alarmas,en_alarma_ac,vlinea,vgen, emergencia;
int cont_linea,cont_gen,relON,relSTART,alarma_lum,alarma_ac,pul_emergencia;
int linea, generador,selec_auto,selec_prueba,faltafase,paradaem,pulalarma;

//const int RST = 49;
//const int MIISO = 50;
//const int MOOSI = 51;
//const int SCKK = 52;
//const int SSS = 53;
//
const int TXD3 = 14;
const int RXD3 = 15;
const int EN = 46;
int const s=A15;


void setup() {
  
   // Serial.begin(9600);

 // Serial.println("Modbus RTU Server LED");

//   start the Modbus RTU server, with (slave) id 3
  if (!ModbusRTUServer.begin(3, 9600, SERIAL_8N1)) {//configuracion serial, dataset, paridad, stop bit
    Serial.println("Failed to start Modbus RTU Server!");
    while (1);
  }
  
  // configure a single coil at address 0x00
  ModbusRTUServer.configureCoils(0x05, 2);
  // configure discrete inputs at address 0x04
  ModbusRTUServer.configureDiscreteInputs(0x00, 2);
  //ModbusRTUServer.configureDiscreteInputs(0x01, 1);
 


//  pinMode(s, OUTPUT);
 delay(1000); 
pinMode(DO1, OUTPUT);   pinMode(DO2, OUTPUT);
pinMode(DO3, OUTPUT);   pinMode(DO4, OUTPUT);
pinMode(DO5, OUTPUT);   pinMode(DO6, OUTPUT);
pinMode(DO7, OUTPUT);   pinMode(DO8, OUTPUT);
pinMode(DO9, OUTPUT);   pinMode(DO10, OUTPUT);
pinMode(DO11, OUTPUT);  pinMode(DO12, OUTPUT);

pinMode(DI1, INPUT);   pinMode(DI2, INPUT);
pinMode(DI3, INPUT);   pinMode(DI4, INPUT);
pinMode(DI5, INPUT);   pinMode(DI6, INPUT);
pinMode(DI7, INPUT);   pinMode(DI8, INPUT);
pinMode(DI9, INPUT);   pinMode(DI10, INPUT);
pinMode(DI11, INPUT);  pinMode(DI12, INPUT);

  cont_linea=DO1;
  cont_gen=DO2;
  relON=DO3;
  relSTART=DO4;
  alarma_lum=DO5;
  alarma_ac=DO6;

  linea=DI1;
  generador=DI2;
  selec_auto=DI3;
  selec_prueba=DI4;
  
  pulalarma=DI5;
  pul_emergencia=DI12;
  
  emergencia=false;
  en_alarma_ac=true;

  attachInterrupt(digitalPinToInterrupt(pul_emergencia), presionado, CHANGE);

  //ModbusRTUServer.discreteInputWrite(0x00, digitalRead(linea));
   // ModbusRTUServer.discreteInputWrite(0x01, digitalRead(generador));
  //paradaem=I6;
 // pulalarma=I7; 

//  digitalWrite(cont_gen,LOW);
//  digitalWrite(relON,LOW);
//  digitalWrite(relSTART,LOW);
//  alarmas=false;
//  en_alarma_ac=true;
//  if(digitalRead(linea)==HIGH){
//    digitalWrite(cont_linea,HIGH);
//    vlinea=true;
//  }

//interrupts();
}
  
void loop() {  
  ModbusRTUServer.poll();
  if(alarmas){
    digitalWrite(alarma_lum,HIGH);
    
    if(digitalRead(pulalarma)==HIGH){
    do{}
    while(digitalRead(pulalarma)==HIGH);
    en_alarma_ac=!en_alarma_ac; 
    }
    digitalWrite(alarma_ac,en_alarma_ac);
  }
  else{
    digitalWrite(alarma_lum,LOW);
    digitalWrite(alarma_ac,LOW);
  }

  if(digitalRead(selec_auto)==HIGH){
    
  
  if(!emergencia){
      if(digitalRead(linea)==HIGH ){
        ModbusRTUServer.discreteInputWrite(0x00, int(digitalRead(linea)));
        ModbusRTUServer.discreteInputWrite(0x01, int(digitalRead(generador)));
      
  digitalWrite(cont_gen,LOW); ModbusRTUServer.coilWrite(0x06,int(LOW));
  digitalWrite(relON,LOW);
  delay(200);  
  digitalWrite(cont_linea,HIGH);  ModbusRTUServer.coilWrite(0x05,int(HIGH));
  alarmas=false;
  en_alarma_ac=true;  
}
if(digitalRead(linea)==LOW && alarmas==false && !emergencia){
  ModbusRTUServer.discreteInputWrite(0x00, int(digitalRead(linea)));
  ModbusRTUServer.poll();  
  transferencia();  
}  
 
}
else{
  delay(100);
  digitalWrite(relSTART,LOW);
  digitalWrite(relON,LOW);
  digitalWrite(cont_linea,LOW);ModbusRTUServer.coilWrite(0x05,int(LOW));
  digitalWrite(cont_gen,LOW); ModbusRTUServer.coilWrite(0x06,int(LOW));
  alarmas=true;  
}

}  
if(digitalRead(selec_auto)==LOW){
  ModbusRTUServer.discreteInputWrite(0x00, int(digitalRead(linea)));
  ModbusRTUServer.discreteInputWrite(0x01, int(digitalRead(generador)));
  
  int contactor_linea= ModbusRTUServer.coilRead(0x05);
  if(contactor_linea){
    digitalWrite(cont_gen,LOW);ModbusRTUServer.coilWrite(0x06,int(LOW));
    delay(300);
    digitalWrite(cont_linea,HIGH);    
  }
  else{
    digitalWrite(cont_linea,LOW);
  }
    int contactor_gen= ModbusRTUServer.coilRead(0x06);
  if(contactor_gen){
    digitalWrite(cont_linea,LOW);ModbusRTUServer.coilWrite(0x05,int(LOW));
    delay(300);
    digitalWrite(cont_gen,HIGH);    
  }
  else{
    digitalWrite(cont_gen,LOW);
  }
}
}

void transferencia(){
  digitalWrite(cont_linea,LOW);ModbusRTUServer.coilWrite(0x05,int(LOW));
  
  digitalWrite(relON,HIGH);
  delay(100);
  int i=0;
  while(i<3 && digitalRead(generador)==LOW && !emergencia){
    digitalWrite(relSTART,HIGH);
    ModbusRTUServer.poll();
    delay(1000+i*700);
    digitalWrite(relSTART,LOW);
    ModbusRTUServer.poll();
    delay(500);
    i++;
    presionado();
    }    
    if(digitalRead(generador)==HIGH && !emergencia){
      ModbusRTUServer.discreteInputWrite(0x01, int(digitalRead(generador)));
      digitalWrite(cont_gen,HIGH); ModbusRTUServer.coilWrite(0x06,int(HIGH));
    }
    else{
      alarmas=true;
      digitalWrite(relON,LOW);
    }      
}

void presionado(){
  delayMicroseconds(200000);
    if(digitalRead(pul_emergencia)==LOW){    
    emergencia=true;}
    else{
      emergencia=false;}
}
