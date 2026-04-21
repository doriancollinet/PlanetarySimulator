Planetary Simulator

The goal of this project is to design an interactive 2D simulator of celestial bodies moving under mutual gravitational attraction. The simulator must be displayable on screen and the user must be able to add or remove celestial bodies.

To run the simulator on Ubuntu, you must follow those instructions.

Get the project :
1. Make sure you have been added as collaborator to the project
2. Open a Terminal window, go to the repository where you want to install the project and run the command: "git clone git@github.com:doriancollinet/PlanetarySimulator.git"

Install the libin103 library :
3. Download the last version of the libin103 library with "https://perso.ensta-paris.fr/~chapoutot/teaching/in103/practical-work/libin103-1.4.2.tar.gz"
4. Open the archive
5. Create a folder named "Library" at your root ("Home" repository)
6. Copy and paste the libin103 library in this folder
7. Open a Terminal window, go to the libin103-1.4.2 repository and run "make"
8. Make sure that the libin103.a file exists in the source repository

Install the Raylib library :
9. Open a Terminal window and run : "sudo apt install build-essential git"
10. Run "sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev"
11. Run "cd ~/Library/"
12. Run "git clone https://github.com/raysan5/raylib.git"
13. Run "cd raylib/src/"
14. Run "make PLATFORM=PLATFORM_DESKTOP"
15. Make sure that the libraylib.a file exists in the src repository

Run the simulator :
16. Open the folder of the Planetary Simulator project with Visual Studio Code
17. Open a Terminal window in VS Code and run "make"
18. Run "./main.x" and enjoy!!!

= MORE =
To get the suggestions of the functions from the libraries used in the code, you need to :
1. Open the Configurations JSON file with the search bar at the top of the VS Code window
2. Add "~/Library/libin103-1.4.2/include" and "~/Library/raylib/src" (with the quotes) after the line "${workspaceFolder}/**" (do not forget commas between each line to separate the paths to the different libraries)
Now you are ready to code with us!