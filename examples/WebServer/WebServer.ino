/*
 Web Server

 A simple web server that shows the value of the analog input pins.

 created 18 Dec 2009
 by David A. Mellis
 modified 9 Apr 2012
 by Tom Igoe
 modified 02 Sept 2015
 by Arturo Guadalupi
 
 */

#include <SPI.h>
#include <Ethernet.h>

#if defined(PIN_I0_12)
uint32_t analogInputs[] = { I0_7, I0_8, I0_9, I0_10, I0_11, I0_12 };
const char* analogInputsNames[] = { "I0.7", "I0.8", "I0.9", "I0.10", "I0.11", "I0.12" };
#elif defined(PIN_I0_5)
uint32_t analogInputs[] = { I0_2, I0_3, I0_4, I0_5 };
const char* analogInputsNames[] = { "I0.2", "I0.3", "I0.4", "I0.5" };
#else
uint32_t analogInputs[] = { };
const char* analogInputsNames[] = { };
#endif  // defined(PIN_I0_12)

// Enter a MAC address and IP address for your controller below.
// The IP address will be dependent on your local network:
#if defined(ETHERNET_GET_HARDWARE_MAC)
// This platform can read the MAC from the hardware
byte *mac = ETHERNET_AUTO_MAC;
#else
byte mac[] = {
  0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED
};
#endif
IPAddress ip(10, 10, 10, 4);

// Initialize the Ethernet server library
// with the IP address and port you want to use
// (port 80 is default for HTTP):
EthernetServer server(80);

void setup() {
  // Open serial communications and wait for port to open:
  Serial.begin(115200);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }
  Serial.println("Ethernet WebServer Example");

  // start the Ethernet connection and the server:
  Ethernet.begin(mac, ip);

  // Check for Ethernet hardware present
  if (Ethernet.hardwareStatus() == EthernetNoHardware) {
    Serial.println("Ethernet shield was not found.  Sorry, can't run without hardware. :(");
    while (true) {
      delay(1); // do nothing, no point running without Ethernet hardware
    }
  }
  if (Ethernet.linkStatus() == LinkOFF) {
    Serial.println("Ethernet cable is not connected.");
  }

  // start the server
  server.begin();
  Serial.print("server is at ");
  Serial.println(Ethernet.localIP());
}


void loop() {
  // listen for incoming clients
  EthernetClient client = server.available();
  if (client) {
    Serial.println("new client");
    // an HTTP request ends with a blank line
    bool currentLineIsBlank = true;
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        // if you've gotten to the end of the line (received a newline
        // character) and the line is blank, the HTTP request has ended,
        // so you can send a reply
        if (c == '\n' && currentLineIsBlank) {
          // send a standard HTTP response header
          client.println("HTTP/1.1 200 OK");
          client.println("Content-Type: text/html");
          client.println("Connection: close");  // the connection will be closed after completion of the response
          client.println("Refresh: 5");  // refresh the page automatically every 5 sec
          client.println();
          client.println("<!DOCTYPE HTML>");
          client.println("<html>");
          // output the value of each analog input pin
          for (size_t c = 0; c < sizeof(analogInputs); c++) {
            int sensorReading = analogRead(analogInputs[c]);
            client.print("analog input ");
            client.print(analogInputsNames[c]);
            client.print(" is ");
            client.print(sensorReading);
            client.println("<br />");
          }
          client.println("</html>");
          break;
        }
        if (c == '\n') {
          // you're starting a new line
          currentLineIsBlank = true;
        } else if (c != '\r') {
          // you've gotten a character on the current line
          currentLineIsBlank = false;
        }
      }
    }
    // give the web browser time to receive the data
    delay(1);
    // close the connection:
    client.stop();
    Serial.println("client disconnected");
  }
}
