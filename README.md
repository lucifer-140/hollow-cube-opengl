# Hollow Cube with FreeGLUT

This project is a Computer Graphics assignment that implements a **3D hollow cube** using OpenGL and FreeGLUT:
- A **transparent outer solid cube**  
- A **wireframe inner cube**  
- With **interactive UI controls** (checkboxes + reset button)  

---

## ✨ Features
- ✅ Rotating, scaling, and translating animations  
- ✅ UI overlay with checkboxes and reset button  
- ✅ Lighting and transparency (alpha blending)  
- ✅ Wireframe inner cube visible inside outer transparent cube  

---

## 📂 Repository Structure
```
src/            -> C++ source code (main.cpp)
latex/          -> LaTeX report source + compiled PDF
```

---

## 🚀 Build & Run

### Linux
```bash
sudo apt-get install freeglut3-dev
g++ src/main.cpp -lGL -lGLU -lglut -o hollow_cube
./hollow_cube
```

### Windows (MinGW / MSYS2)
```bash
g++ src/main.cpp -lfreeglut -lopengl32 -lglu32 -o hollow_cube.exe
hollow_cube.exe
```

### macOS
```bash
brew install freeglut
g++ src/main.cpp -framework OpenGL -framework GLUT -o hollow_cube
./hollow_cube
```

---

## 📑 Report
The full documentation can be found here:  
👉 [Final Report (PDF)](latex/Laporan.pdf)

---

## 📸 Screenshots
Outer transparent cube with inner wireframe:  
![Screenshot](latex/screenshot1.png)

---

## 📜 License
This project is licensed under the **MIT License**.
