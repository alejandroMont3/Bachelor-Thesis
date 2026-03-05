#include <SPI.h>
#include <Ethernet2.h>
#include <utility/w5500.h>

#include <ArduinoRS485.h> // ArduinoModbus depends on the ArduinoRS485 library
#include <ArduinoModbus.h>

#include <TimerFour.h> // Used to poll values

const int ledPin = LED_BUILTIN;
const int pinTCP = 10;

//Ethernet2 expample recycled code
 byte mac[] = {
  0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED
};
IPAddress ip(192, 168, 100, 177);

//502 is the port for Modbus
EthernetServer server(502);

ModbusTCPServer modbusTCPServer;
EthernetClient client;


void setup() {
  Serial.begin(9600);
  
  //Initialize Ethernet Module  
  Ethernet.init(53);//Because SS pin is different on arduino shield
  Ethernet.begin(mac, ip);
  server.begin();
  delay(200);
   
    // start the Modbus TCP server
  if (!modbusTCPServer.begin()) {
    Serial.println("Failed to start Modbus TCP Server!");
    while (1);
  }
  Serial.println("Modbus TCP INICIADO");
  // configure a single coil at address 0x01
  modbusTCPServer.configureCoils(0x01, 1);

  // start the Modbus RTU server, with (slave) id 1
  if (!ModbusRTUServer.begin(1, 9600,SERIAL_8E1)) {//SERIAL_8N1
    Serial.println("Failed to start Modbus RTU Server!");
    while (1);
  }
  Serial.println("Modbus RTU INICIADO");
    // configure a single coil at address 0x00
  ModbusRTUServer.configureCoils(0x00, 1);

  
  // configure the LED
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
    // configure the pinTCP
  pinMode(pinTCP, OUTPUT);
  digitalWrite(pinTCP, LOW);
  

  // listen for incoming clients
   client = server.available();
  
  if (client) {
    // a new client connected
    Serial.println("new client");
      // let the Modbus TCP accept the connection 
    modbusTCPServer.accept(client);}

  Timer4.initialize(1000);
  Timer4.attachInterrupt(poller); // poller to run every 0.001
}
void poller(void){
//ModbusRTUServer.poll();
//updateLED();
  if (client.connected()) {
      // poll for Modbus TCP requests, while client connected
      modbusTCPServer.poll();

      // update the LED
     // updateTCP();
   }
   else{
    //Serial.println("client disconnected");
     // listen for incoming clients
  client = server.available();
  if (client) {
    // a new client connected
    Serial.println("new client");
      // let the Modbus TCP accept the connection 
    modbusTCPServer.accept(client);}
   }
}
void loop() {


//codigo de funcionamiento del plc
   //ModbusRTUServer.poll();

  updateLED();
  updateTCP();

}

void updateLED() {
      // poll for Modbus RTU requests
  ModbusRTUServer.poll();
  // read the current value of the coil
  int coilValue = ModbusRTUServer.coilRead(0x00);

  if (coilValue) {
    // coil value set, turn LED on
    digitalWrite(ledPin, HIGH);
  } else {
    // coil value clear, turn LED off
    digitalWrite(ledPin, LOW);
  }
}


void updateTCP() {
  // read the current value of the coil
  int coilValue = modbusTCPServer.coilRead(0x01);

  if (coilValue) {
    // coil value set, turn LED on
    digitalWrite(pinTCP, HIGH);
  } else {
    // coild value clear, turn LED off
    digitalWrite(pinTCP, LOW);
  }
}
