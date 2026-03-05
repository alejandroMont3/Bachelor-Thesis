/*
  WiFi Modbus TCP Server LED

  This sketch creates a Modbus TCP Server with a simulated coil.
  The value of the simulated coil is set on the LED

  Use Arduino AVR boards 1.6.21

  Circuit:
   - MAX485 Module
   - Wiz5500 Ethernet Module SS is pin 53

  created 16 July 2018
  by Alejandro Montellano
*/

#include <SPI.h>
#include <Ethernet2.h>
#include <utility/w5500.h>


#include <ArduinoRS485.h> // ArduinoModbus depends on the ArduinoRS485 library
#include <ArduinoModbus.h>


//#include <ModbusRTUSlave.h> //Other Modbus libraries may have the same .h file name so uninstall or change file names
//
//// size of data which will be read and written
//#define DATA_SIZE 100
//// data array which will be read and written
//u16 _D[DATA_SIZE];
//
//// address (kind of name) of above data, may be anything
//#define VIRTUAL_ADDRESS 0x7000
//
//#define OUR_ID_AS_A_SLAVE 101
//#define PIN_CONNECTED_TO_BOTH_DE_AND_RE 46
//
//ModbusRTUSlave rtu(OUR_ID_AS_A_SLAVE, &Serial3, PIN_CONNECTED_TO_BOTH_DE_AND_RE);


const int ledPin = LED_BUILTIN;

//Ethernet2 expample recycled code
 byte mac[] = {
  0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED
};
IPAddress ip(192, 168, 100, 177);

//502 is the port for Modbus
EthernetServer server(502);


ModbusTCPServer modbusTCPServer;

void setup() {
  //Initialize serial and wait for port to open:
  Serial.begin(9600);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }
  //Initialize Ethernet Module
  
  Ethernet.init(53);//Because SS pin is different on arduino shield
  Ethernet.begin(mac, ip);
  server.begin();
  delay(200);
  
  Serial.print("IP del dispositivo: ");
  Serial.println(Ethernet.localIP());
  Serial.println("Modbus TCP Server LED");


////Initialize RS485 module
//  rtu.addWordArea(VIRTUAL_ADDRESS, _D, DATA_SIZE);
//  rtu.begin(9600);
//
//  // set some value in data array to test if master can read and modify it
//  _D[0] = 160;

  
  // start the Modbus TCP server
  if (!modbusTCPServer.begin()) {
    Serial.println("Failed to start Modbus TCP Server!");
    while (1);
  }

  // configure the LED
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // configure a single coil at address 0x00
  modbusTCPServer.configureCoils(0x00, 1);
}

void loop() {
//    // waiting for requests from master
//  // reading and writing _D according to requests from master happens here
//  rtu.process();
  
  // listen for incoming clients
  EthernetClient client = server.available();
  
  if (client) {
    // a new client connected
    Serial.println("new client");

    // let the Modbus TCP accept the connection 
    modbusTCPServer.accept(client);

    while (client.connected()) {
      // poll for Modbus TCP requests, while client connected
      modbusTCPServer.poll();

      // update the LED
      updateLED();
    }

    Serial.println("client disconnected");
  }

}

void updateLED() {
  // read the current value of the coil
  int coilValue = modbusTCPServer.coilRead(0x00);

  if (coilValue) {
    // coil value set, turn LED on
    digitalWrite(ledPin, HIGH);
  } else {
    // coild value clear, turn LED off
    digitalWrite(ledPin, LOW);
  }
}
