<p align="center">
  <a href="https://github.com/Helminth117">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/Helminth117/Helminth117/main/assets/icono-blanco-transparente.png">
      <img src="https://raw.githubusercontent.com/Helminth117/Helminth117/main/assets/icono-negro-transparente.png" alt="helminth117" width="64">
    </picture>
  </a>
</p>

<h1 align="center">Sensor de nivel de agua</h1>

<p align="center">Un ESP32 lee un sensor de agua y sirve una página con la gráfica en tiempo real.</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-0D0D0D?style=flat-square&labelColor=0D0D0D&logoColor=F5F5F5&logo=espressif" alt="ESP32">
  <img src="https://img.shields.io/badge/Arduino-0D0D0D?style=flat-square&labelColor=0D0D0D&logoColor=F5F5F5&logo=arduino" alt="Arduino">
  <img src="https://img.shields.io/badge/Chart.js-0D0D0D?style=flat-square&labelColor=0D0D0D&logoColor=F5F5F5&logo=chartdotjs" alt="Chart.js">
</p>

El ESP32 se conecta al Wi-Fi y levanta un servidor web en el puerto 80:

| Ruta | Qué devuelve |
|---|---|
| `/` | Página con la gráfica del nivel (Chart.js), que se actualiza cada 2 segundos |
| `/nivel` | `{"nivel": 0-100}`, la lectura analógica del sensor convertida a porcentaje |

## Montaje

- Placa: ESP32 (cualquier placa de desarrollo con Wi-Fi).
- Sensor de agua analógico en el **GPIO 34**.

## Uso

1. Abre `agua.ino` en el IDE de Arduino con el núcleo de ESP32 instalado.
2. Escribe el nombre y la contraseña de tu red en `ssid` y `password`.
3. Súbelo a la placa y abre el monitor serie (115200 baudios) para ver la IP.
4. Entra en esa IP desde un navegador de la misma red.

La gráfica carga Chart.js desde un CDN, así que el navegador necesita internet.

---

<p align="center">
  <a href="https://github.com/Helminth117">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/Helminth117/Helminth117/main/assets/logotipo-blanco-transparente.png">
      <img src="https://raw.githubusercontent.com/Helminth117/Helminth117/main/assets/logotipo-negro-transparente.png" alt="helminth117" width="180">
    </picture>
  </a>
</p>
