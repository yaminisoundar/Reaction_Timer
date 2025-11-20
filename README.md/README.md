# Reaction Timer (C / CMake Project) ⏱️

A reaction-time measurement project implemented in C using a modular architecture.  
The project separates the **application layer** and **hardware abstraction layer (HAL)** for clean organization and portability.

---

## 📂 Project Structure
Reaction_Timer/
│── as1/
│ ├── app/
│ │ ├── include/
│ │ ├── src/
│ │ │ └── main.c
│ │ └── CMakeLists.txt
│ ├── hal/
│ │ ├── include/hal/
│ │ │ ├── joystick.h
│ │ │ └── led.h
│ │ ├── src/
│ │ │ ├── joystick.c
│ │ │ └── led.c
│ │ └── CMakeLists.txt
│── CMakeLists.txt
│── README.md
│── .gitignore
│── asl-capture.txt


---

## 🛠️ Features
- Measures user reaction time using input triggers  
- HAL for joystick and LED handling  
- Clean C module structure with headers + source folders  
- CMake build system (supports Linux, macOS, Windows)

---

## ▶️ How to Build

### 1. Create a build directory
```bash
mkdir build
cd build
cmake . .
make
./ReactionTimer