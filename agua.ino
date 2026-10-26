#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "TU_RED_WIFI";        // Cambia por tu red WiFi
const char* password = "TU_CONTRASENA";  // Cambia por tu contraseña

WebServer server(80);

const int sensorPin = 34; // Pin analógico del sensor

// Página HTML principal (con actualización automática)
const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <title>Nivel de Agua en Tiempo Real</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
  <style>
    body { 
      font-family: Arial, sans-serif; 
      text-align: center; 
      background: #f0f8ff;
      color: #333;
      margin: 0;
      padding: 20px;
    }
    .container {
      width: 90%;
      max-width: 600px;
      margin: auto;
    }
    canvas {
      background: #fff;
      border-radius: 10px;
      box-shadow: 0 0 10px rgba(0,0,0,0.2);
    }
    h1 {
      color: #0077b6;
      margin-bottom: 20px;
    }
    #nivel {
      font-size: 18px;
      margin-top: 15px;
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>💧 Nivel de Agua en Tiempo Real</h1>
    <canvas id="chart" height="200"></canvas>
    <p id="nivel">Cargando...</p>
  </div>

  <script>
    const ctx = document.getElementById('chart').getContext('2d');
    const chart = new Chart(ctx, {
      type: 'line',
      data: {
        labels: [],
        datasets: [{
          label: 'Nivel (%)',
          data: [],
          borderColor: '#0077b6',
          backgroundColor: 'rgba(0, 119, 182, 0.2)',
          borderWidth: 2,
          fill: true,
          tension: 0.3
        }]
      },
      options: {
        responsive: true,
        scales: {
          y: {
            beginAtZero: true,
            max: 100
          }
        }
      }
    });

    async function actualizarDatos() {
      try {
        const res = await fetch('/nivel?_=' + new Date().getTime()); // evita caché
        if (!res.ok) throw new Error("Error HTTP");
        const data = await res.json();
        const nivel = data.nivel;
        document.getElementById('nivel').innerHTML = "Nivel actual: <b>" + nivel + "%</b>";

        const hora = new Date().toLocaleTimeString();
        chart.data.labels.push(hora);
        chart.data.datasets[0].data.push(nivel);

        if (chart.data.labels.length > 15) {
          chart.data.labels.shift();
          chart.data.datasets[0].data.shift();
        }

        chart.update();
      } catch (err) {
        console.error("Error al actualizar:", err);
        document.getElementById('nivel').textContent = "Error de conexión...";
      }
    }

    setInterval(actualizarDatos, 2000);
    actualizarDatos(); // Llamada inicial
  </script>
</body>
</html>
)=====";

void handleRoot() {
  server.send_P(200, "text/html", MAIN_page);
}

void handleNivel() {
  int valor = analogRead(sensorPin);
  int nivel = map(valor, 0, 4095, 0, 100);

  String json = "{\"nivel\": " + String(nivel) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Conectando a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi conectado!");
  Serial.print("🌐 IP del ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/nivel", handleNivel);

  server.begin();
  Serial.println("🚀 Servidor web iniciado");
}

void loop() {
  server.handleClient();
}
