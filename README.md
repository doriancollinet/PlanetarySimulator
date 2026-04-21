Planetary Simulator

The goal of this project is to design an interactive 2D simulator of celestial bodies moving under mutual gravitational attraction. The simulator must be displayable on screen and the user must be able to add or remove celestial bodies.

To run the simulator on Ubuntu, you must follow those instructions.

Get the project :
1. Make sure you have been added as collaborator to the project
2. Open a Terminal window, locate yourself in the repository you want to install the project and execute the command: "git clone git@github.com:doriancollinet/PlanetarySimulator.git"
3. Execute "git pull" to make sure you have the last version of the project

Install the libin103 library :
4. Download the last version of the libin103 library with "https://perso.ensta-paris.fr/~chapoutot/teaching/in103/practical-work/libin103-1.4.2.tar.gz"
5. Open the archive
6. Create a folder named "Library" at your root ("Home" repository)
7. Copy and paste the libin103 library in this folder
8. Open a Terminal windows, go to the libin103-1.4.2 repository and execute "make"
9. Make sure that the libin103.a file exists in the source repository

Install the Raylib library :
10. Open a Terminal window and run : "sudo apt install build-essential git"
11. Run "sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev"
