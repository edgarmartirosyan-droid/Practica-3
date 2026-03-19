#include <WiFi.h>
#include <WebServer.h>

// Configura tu red WiFi
const char* ssid = "JeyTri";        // Cambia por tu SSID
const char* password = "77777777"; // Cambia por tu contraseña

WebServer server(80);

// Página HTML con JavaScript - Adaptado de tu ejemplo
String HTML = "<!DOCTYPE html>"
              "<html>"
              "<head>"
              "<meta name='viewport' content='width=device-width, initial-scale=1'>"
              "<style>"
              "body { font-family: Arial; text-align: center; margin-top: 50px; }"
              "button { background-color: #4CAF50; color: white; padding: 15px 25px;"
              "font-size: 18px; border: none; border-radius: 5px; cursor: pointer; }"
              "button:hover { background-color: #45a049; }"
              "p { font-size: 20px; color: #333; margin-top: 30px; }"
              "h1 { color: #2c3e50; }"
              "</style>"
              "</head>"
              "<body>"
              "<h1>ESP32 Web Server - Mi Primer JavaScript</h1>"
              
              "<button type='button' onclick='document.getElementById(\"demo\").innerHTML = Date()'>"
              "Click me to display Date and Time</button>"
              
              "<p id='demo'></p>"
              
              "</body>"
              "</html>";

void handle_root() {
  server.send(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Conectando a WiFi...");
  
  WiFi.begin(ssid, password);
  
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(1000);
    Serial.print(".");
    intentos++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("");
    Serial.println("WiFi conectado!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    
    server.on("/", handle_root);
    server.begin();
    Serial.println("Servidor HTTP iniciado");
    Serial.println("Abre un navegador y ve a: http://" + WiFi.localIP().toString());
  } else {
    Serial.println("");
    Serial.println("Error: No se pudo conectar a WiFi");
  }
}

void loop() {
  server.handleClient();
}