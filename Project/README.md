# COMCS Project - Environmental Monitoring System Temperature & Humidity Control

> This project, developed for the **COMCS (Communication Technologies for Critical Systems)** course at the **Instituto Superior de Engenharia do Porto (ISEP)**, adresses a smart IoT system for real-time monitoring of temperature and humidity using ESP32 devices, a UDP server, and a web-based visualization dashboard.

---

## 👨‍💻 Author

- **Henrique Teixeira - 1200883**

**Instituto Superior de Engenharia do Porto (ISEP), Portugal**  
*Master’s Degree in Critical Computing Systems Engineering*

📧 Email: [henriqueteixeira227@gmail.com]  
🔗 LinkedIn: [https://www.linkedin.com/in/henrique-teixeira-032562261](https://www.linkedin.com/in/henrique-teixeira-032562261)

---

## 🧭 Project Overview

This project implements a **distributed monitoring solution** designed to maintain optimal **temperature and humidity** conditions during production, storage, and transportation of sensitive products.

It integrates **ESP32 microcontrollers**, a **UDP-based server**, and a **web interface** to ensure continuous data collection and visualization.  
The full project description, including objectives, detailed requirements, and system design, is documented in **`Project.pdf`**.

---

## ⚙️ What the Project Does

- **ESP32 sensor nodes** measure temperature and humidity at regular intervals.  
- Each node sends the readings to a **central UDP server** using the UDP protocol.  
- The **server** logs all received data in CSV files and manages multiple connections simultaneously.  
- A **web dashboard** built with Chart.js reads the logged data and displays it as dynamic temperature and humidity charts.  
- The system provides a simple, low-cost, and scalable solution for **environmental monitoring** in industrial contexts.

---

## 🧩 System Components

| Component | Description |
|------------|-------------|
| **ESP32 Client (projetoCOMCS.ino)** | Reads temperature and humidity data and transmits it via UDP. |
| **UDP Server (udp_projeto.c)** | Receives data from multiple ESP32 clients, logs it, and monitors performance. |
| **Web Dashboard (index.html)** | Visualizes the logged data using interactive charts (Chart.js). |
| **Logs (logs/*.csv)** | Store timestamped temperature and humidity records for analysis. |
| **Project Report (Project.pdf)** | Contains the complete project specification, context, and requirements. |

---

## 🗂️ Project Structure

```text
Project/
├── Project.pdf                        # Full project description and specifications
├── projetoCOMCS/
│   └── projetoCOMCS.ino               # ESP32/Arduino client code
└── UDP_project/
    ├── index.html                     # Web dashboard (Chart.js visualization)
    └── servidor/
        ├── udp_projeto.c              # UDP server source code
        ├── makefile                   # Build file for server
        ├── udp_projeto                # Compiled server executable
        ├── udp_projeto.o              # Object file
        └── logs/
            └── 20231218234918.csv     # Example logged data
```

---

## 🚀 How It Works

1. **ESP32 Clients** periodically measure temperature and humidity.  
2. The readings are transmitted to the **UDP server**, which records them in CSV files.  
3. The **Web Dashboard** reads these CSV files and presents the data as real-time charts for monitoring trends.

---

## 🧰 How to Run

### 🖥️ UDP Server
Compile and run the server:
```bash
cd `Project/UDP_project/index.html`
make
./udp_projeto
```

This starts the UDP server and creates log files in the `logs/` directory.

### 🌡️ ESP32 Client
1. Open `projetoCOMCS.ino` in **Arduino IDE**.  
2. Configure Wi-Fi credentials and the server’s IP address.  
3. Upload the code to your ESP32 device.

### 📊 Web Dashboard
1. Open `Project/UDP_project/index.html` in your browser.  
2. Upload the CSV file in `Project/UDP_project/servidor/logs` onto the web dashboard to display the data from the CSV logs.

---

## 📘 Documentation

All technical requirements and detailed explanations are available in:
```
Project/Project.pdf
```

---

## 🏁 Summary

This project demonstrates a complete **IoT-based environmental monitoring solution** that integrates:
- **Embedded systems (ESP32)**
- **Networking (UDP protocol)**
- **Web visualization (Chart.js)**

It provides an efficient, modular, and scalable approach to maintaining product quality through continuous environmental monitoring.
