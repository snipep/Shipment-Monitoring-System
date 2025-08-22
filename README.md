# Shipment Monitoring Project: Firmware

This repository contains the firmware for a smart shipment tracking system. The system is designed to monitor the condition and location of packages in real-time. It uses a two-device setup: a portable **Monitoring Device** that stays with the package and a **Host Device** on the transport vehicle that acts as a gateway to the internet.

---

## The Components: The "What" and "How" 🛠️

The system is broken down into two main hardware components.

### The Monitoring Device (The "Scout")

This is a small, battery-powered device that travels with the shipment. It's packed with sensors to keep a constant watch on the package's environment.

* **What it does:** It continuously gathers data from its sensors.
* **Sensors:**
    * **Temperature & Humidity:** Ensures sensitive goods are not exposed to damaging conditions.
    * **Light:** Detects if the package has been opened.
    * **Gas:** Monitors for spoilage or harmful fumes.
    * **Acceleration:** Tracks impacts and tilting of the package.

---

### The Host Device (The "Commander")

The Monitoring Device reports its data to the **Host Device**, a more powerful unit located on the vehicle. This device acts as the central communication hub.

* **How they communicate:** The Monitoring Device sends its sensor readings to the Host Device using **ESP-NOW**, a fast and reliable peer-to-peer wireless protocol.
* **What the Host Device does:**
    * It collects the sensor data from the Monitoring Device.
    * It checks the data against predefined thresholds. If a value is too high (e.g., temperature, impact force), it sends an alert via **SMS** to a designated phone number.
    * Its main job is to push the sensor data to an **MQTT broker** using a cellular connection, making the data accessible remotely.
    * It also has GPS capability to track the shipment's exact location.

---

## The Technical Foundation: How It's Built 💻

* **Firmware:** The code running on both devices is written in **C++** using the Arduino framework, providing high performance and direct hardware control.
* **Protocols:**
    * **ESP-NOW:** Used for efficient, short-range communication between the two devices.
    * **MQTT:** The protocol used to publish sensor data over the cellular network. It’s lightweight and reliable, making it ideal for IoT applications.
* **Modem Control:** The cellular modem is controlled using **AT Commands**, the industry standard for communicating with cellular and modem hardware.