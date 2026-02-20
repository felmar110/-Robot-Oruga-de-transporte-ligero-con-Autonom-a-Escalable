# 🐛 Prototipo de Robot Tipo Oruga para Transporte de Pequeña Mercancía con Arquitectura de Autonomía Escalable

> Proyecto mecatrónico integral: diseño mecánico, electrónica con PCB propia, control embebido con ESP32, e interfaz Bluetooth + LCD.

---

## 🚀 Descripción General
Este proyecto implementa un **robot autónomo tipo oruga** capaz de transportar hasta **2 kg** de carga en entornos con obstáculos. Integra:

- **Diseño mecánico** con análisis cinemático, dinámico y estructural (Von Mises y desplazamientos). 
- **Arquitectura electrónica** con **PCB personalizada** para potencia/señal, relés, reguladores y conectividad de sensores/actuadores. (Incluye archivos PDF de PCB). 
- **Control embebido** con **ESP32**: control diferencial por DAC (pines 25 y 26), control de servos (PIN 15 y PIN 2), y relés para inversión de giro. 
- **Interfaz de usuario**: **Bluetooth** + **LCD I2C 20x4 (0x27)** con mensajes de estado, seguridad por desconexión y ajuste de velocidad. 

> La memoria técnica completa está en `docs/Proyecto_Diseño_Mecatronico.pdf`.  

---

## 🧭 Arquitectura del Sistema
Se organiza en 6 subsistemas principales:
1) **Unidad de Control (ESP32)**  
2) **Sensórica (Ultrasonido / Cámara / Expansión futura)**  
3) **Actuadores (motores DC + servos)**  
4) **PCB (gestión de potencia y señal)**  
5) **Alimentación (36V / 12V / 5V)**  
6) **Interfaz Humano-Máquina (Bluetooth + LCD + Smartphone)**  

---

## ⚙️ Especificaciones Técnicas Clave
### 🔹 Mecánica
- Masa total del robot: **32 kg**.    
- Capacidad de ascenso por escalones modelada en **tres fases** (contacto, elevación y desplazamiento sobre plano inclinado).    
- **Resultados FEA**: Tensión máx. **5.25e+06 Pa**, Desplazamiento máx. **2.464e-02 mm**.  

### 🔹 Electrónica
- **PCB personalizada** para: motores, servos, sensores, relés, reguladores (36V/12V/5V), LCD I2C, botón de emergencia y módulo de video. (Ver `hardware/PCB_Oruga*.pdf`, `hardware/Pistas_pcb*.pdf`, `Pcb_proteus.png`).

### 🔹 Control Embebido (ESP32)
- Control diferencial por **DAC**: pines **25** y **26**.
- **Servos**: vertical (PIN **15**) y horizontal (PIN **2**).
- **Relés** para inversión de giro (pines **19** y **18** en firmware adjunto).
- **LCD I2C 20x4** (0x27) para estado y telemetría básica.
- **Fail-safe** por desconexión Bluetooth (pone velocidad a cero y muestra estado en LCD). 

> Código base en `src/ESP32_code.ino`

---

## 🎮 Protocolo de Comandos Bluetooth
**Movimiento**  
`W` Avanzar · `S` Retroceder · `A` Izquierda · `D` Derecha · `STOP` Detener

**Velocidades predefinidas**  
`v1` Baja · `v2` Media · `v3` Alta

**Control analógico por joystick**  
`-XnnYnn` Movimiento diferencial · `*XnnYnn` Posición de servos

**Velocidad personalizada**  
`.Vnn` Ajuste directo de referencia DAC

> Panel de control robot de aplicación Bluetooth_Electronics en `src/Bluetooth_Electronics_Panels_0000.kwl`

---

## 📂 Estructura del Repositorio
```
/
├── src/
│   ├── ESP32_code.ino
│   └── Bluetooth_Electronics_Panels_0000.kwl
├── hardware/
│   ├── PCB_Oruga.pdf
│   ├── Pistas_pcb.pdf
│   └── Pcb_proteus.png
├── docs/
│   └── Proyecto_Diseño_Mecatronico.pdf
├── media/
│   ├── fotos_robot/
│   ├── renders/
│       ├── Carro.STEP
│       └── Panel_control_smartphone.jpeg
│   ├── videos/
│   └── diagrams/
│       └── Esquema_robot.png
└── README.md
```

---

## 🧠 Modelo y Cálculos (Resumen)
- **Torque requerido**: ~**10 Nm** a **50 rpm** para la tracción según cálculos en anexos.    
- **Velocidad objetivo** en plano: **0.3 m/s**.    
- **Cinemática diferencial**: cálculo de \(X(t), Y(t)\), corrientes y transformación de coordenadas.    

> Ver detalles, fórmulas y tablas en `docs/Proyecto_Diseño_Mecatronico.pdf`.  

---

## 💰 Evaluación Económica
| Categoría         | Valor (COP)   |
|-------------------|---------------|
| Materiales        | 1,871,060     |
| Mano de obra      | 3,260,346     |
| Costos indirectos | 460,000       |
| **TOTAL**         | **5,591,406** |

*Cálculo consolidado disponible en el documento principal.*  

---

## 🧭 Roadmap de Autonomía (Escalable)
- [ ] Integración **Lidar + SLAM**
- [ ] Planeación de rutas y evasión dinámica de obstáculos
- [ ] Telemetría por **MQTT/WiFi** y panel en tiempo real
- [ ] App móvil de control avanzado
- [ ] Wiki técnica con guías de montaje y mantenimiento

---

## 🖼️ Galería
- `media/fotos_robot/` (fotos de ensamblaje y pruebas)
- `media/renders/` (CAD y renders)
- `media/videos/` (demo en operación)

---

## 🧾 Licencia
**MIT License** 

Copyright (c) 2026 Andres Marcillo

---

## 👥 Autores
- Angie Vanessa Toledo  
- Andrés Felipe Marcillo Meneses  
- Juan Esteban Bolívar  
- Sebastián Monroy Ruiz  

**Proyecto de materia Diseño Mecatrónico - Pregrado de Ingeniería Mecatrónica**
