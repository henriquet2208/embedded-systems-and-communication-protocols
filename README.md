# COMCS — Projects and Laboratory Work

> A complete collection of projects and laboratory exercises developed for the **COMCS (Communication Technologies for Critical Systems)** course at the **Instituto Superior de Engenharia do Porto (ISEP)**.  
> The work integrates **IoT development with ESP32**, **network communication** and **communication protocols**.

---

## 👨‍💻 Author

- **Henrique Teixeira - 1200883**

**Instituto Superior de Engenharia do Porto (ISEP), Portugal**  
*Master’s Degree in Critical Computing Systems Engineering*

📧 Email: [henriqueteixeira227@gmail.com]  
🔗 LinkedIn: [https://www.linkedin.com/in/henrique-teixeira-032562261](https://www.linkedin.com/in/henrique-teixeira-032562261)

---

## 🧭 Overview

This directory combines all practical work completed during the COMCS course:
- The **Project**, a full IoT-based system using the **ESP32** to monitor environmental conditions in real time.  
- The **PL Classes**, explore a series of lab exercises and reports using the **ESP32**.

Together, these projects demonstrate the integration of **embedded development**, **computer communication protocols**, and **computational performance analysis**.

---

## ⚙️ Technologies and Tools

| Category | Technologies |
|-----------|--------------|
| **Programming Languages** | C, Arduino C++, HTML, JavaScript |
| **Embedded Platform** | ESP32 microcontroller |
| **Communication Protocols** | UDP, TCP, MQTT, Wi-Fi |
| **Data Visualization** | app.js (web dashboard), CSV logging |
| **Build Systems** | Make, GCC, Arduino IDE |
| **Operating Environments** | Linux, Microcontroller (ESP32) |

---

## 🧰 How to Run

### 🖥️ For PL Classes
```bash
make
./executable_name
```
Runs the selected C-based experiment and records results for analysis.

### 🌡️ For the ESP32 Project
1. Upload `projetoCOMCS.ino` to your **ESP32** via Arduino IDE.  
2. Compile and run the **UDP server**:
   ```bash
   cd Project/UDP_project/servidor
   make
   ./udp_projeto
   ```
3. Open `Project/UDP_project/index.html` in a browser.
4. Upload the `Project/UDP_project/servidor/logs/.csv` to visualize live or logged data 
---

## 📘 Documentation

Each component includes its own detailed report:
- **`Project/Project.pdf`** — ESP32 IoT system design and implementation.  
- **`PL Classes/*.pdf`** — laboratory reports using ESP32 microcontroller.

---

## 🏁 Summary

The COMCS repository reflects a multidisciplinary approach to **critical systems engineering**, combining:
- **Embedded IoT development (ESP32)**  
- **Network communication and Communication protocols data exchange**  
- **Data visualization and analysis**

Together, these works showcase applied knowledge in **hardware-software integration**, **real-time communication**, and **high-performance computing** within the context of communication technologies critical system design.

---
