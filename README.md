# 🪐 Planetary Simulator

The goal of this project is to design an **interactive 2D simulator of celestial bodies** moving under mutual gravitational attraction. The simulator must be displayable on screen and the user must be able to add or remove celestial bodies.

---

## 🚀 Getting Started (Ubuntu)

### 1. Clone the Project

Make sure you have been added as a collaborator, then open a terminal and run:

```bash
git clone git@github.com:doriancollinet/PlanetarySimulator.git
```

---

### 2. Install the `libin103` Library

1. Download the latest version:
   ```
   https://perso.ensta-paris.fr/~chapoutot/teaching/in103/practical-work/libin103-1.4.2.tar.gz
   ```
2. Open the archive.
3. Create a folder named `Library` at your root (`Home` directory).
4. Copy and paste the `libin103` library into that folder.
5. Open a terminal, navigate to the `libin103-1.4.2` directory and run:
   ```bash
   make
   ```
6. Make sure the `libin103.a` file exists in the `source` directory.

---

### 3. Install the Raylib Library

```bash
sudo apt install build-essential git
sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev

cd ~/Library/
git clone https://github.com/raysan5/raylib.git
cd raylib/src/
make PLATFORM=PLATFORM_DESKTOP
```

Make sure the `libraylib.a` file exists in the `src` directory.

---

### 4. Run the Simulator

1. Open the Planetary Simulator project folder in **Visual Studio Code**.
2. Open a terminal in VS Code and run:
   ```bash
   make
   ./main.x
   ```

Enjoy! 🌌

---

## 🌍 Add Your Own Celestial System

You can add your own celestial system by placing a `.csv` file in the `configs` directory. Two formats are accepted.

### Short version

```
10
Sun,1.989e30,0,0,0,0,696342000,255,161,0
Mercury,3.301e23,57910000000,0,0,47870,2439700,128,128,128
Venus,4.867e24,108200000000,0,0,35020,6051800,255,198,0
Earth,5.972e24,149600000000,0,0,29780,6378000,0,121,241
Moon,7.347e22,149984400000,0,0,30802,1737000,192,192,192
Mars,6.417e23,227900000000,0,0,24130,3389500,230,41,55
Jupiter,1.898e27,778500000000,0,0,13070,69911000,200,130,80
Saturn,5.683e26,1432000000000,0,0,9680,58232000,210,180,100
Uranus,8.681e25,2867000000000,0,0,6810,25362000,135,206,235
Neptune,1.024e26,4515000000000,0,100,5430,24622000,0,80,200
```

The first line is the number of bodies. Each subsequent line follows the format:

```
name, mass, x, y, vx, vy, radius, r, g, b
```

### Long version (with configuration)

```
# PHYSICS_STEP=25.0          # Time step (e.g. 6 minutes) for more stability
# TRAIL_STEP=600.0            # More trail points (e.g. every hour)
# INITIAL_MULTIPLIER=2.0      # Smaller initial multiplier
# INITIAL_TRAIL_LENGTH=224    # Longer trail for better orbital circles
# MAX_PHYSICS_STEP_FACTOR=10.0
# INITIAL_ZOOM=1e-7

8
TRAPPIST-1,2.5e29,0,0,0,0,1.2e8,200,50,50
TRAPPIST-1b,1.0e25,1.6e9,0,0,1.0e5,1.2e7,100,100,255
TRAPPIST-1c,1.2e25,2.2e9,0,0,8.5e4,1.3e7,100,200,255
TRAPPIST-1d,0.4e25,3.0e9,0,0,7.0e4,0.8e7,100,255,100
TRAPPIST-1e,0.8e25,4.0e9,0,0,6.0e4,1.0e7,200,255,100
TRAPPIST-1f,1.4e25,5.0e9,0,0,5.0e4,1.4e7,255,200,100
TRAPPIST-1g,1.3e25,6.5e9,0,0,4.5e4,1.3e7,255,100,100
TRAPPIST-1h,0.4e25,9.0e9,0,0,3.5e4,0.8e7,255,50,50
```

---

## ⚗️ Physical Model

- **Newton's law of universal gravitation** between all celestial bodies
- **Velocity Verlet integration** (2nd order) for position and velocity updates

---

## ⚠️ Known Issues

- For files with **hundreds of bodies**, speeding up the simulation can lead to poor performance. Increase the computing step or decrease the trail length in the file's configuration parameters.

---

## ⚙️ IDE Setup (VS Code IntelliSense)

To get function suggestions from the libraries used in the code:

1. Open the **C/C++ Configurations JSON** file via the VS Code search bar.
2. Add the following paths after the line `"${workspaceFolder}/**"` (don't forget commas between entries):
   ```
   "~/Library/libin103-1.4.2/include",
   "~/Library/raylib/src"
   ```

You're now ready to code!
