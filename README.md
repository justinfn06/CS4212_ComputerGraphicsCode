# Running code
To run the unit tests, do the following:
1. cd buildVCPkg
2. cmake --preset=default ..
3. cmake --build .
4. ctest

To see the image, do the following:
1. cd buildVCPkg
2. cmake --preset=default ..
3. cmake --build . --config Release --target mainCode
4. .\src\Release\mainCode.exe ..\renderlib\.inputs\myScenes\blueHourStreet.json ..\renderlib\.outputs\blueHourStreet.png
5. or to time it: Measure-Command { .\src\Release\mainCode.exe ..\renderlib\.inputs\otherScenes\spheres_1K.json}
6. or if on linux: ./src/mainCode ../renderlib/.inputs/otherScenes/spheres_1K.json ./spheres_1K.png
7. Output image is named "rendered_scene.png" in "buildVCPkg"

# Running on linux akka
1. cd buildVCPkg
2. cmake --build . --config Release --target mainCode
3. ./src/mainCode ../renderlib/.inputs/myScenes/blueHourStreetDiffuse.json output.png
4. scp "nel13942@akka.d.umn.edu:graphics/CS4212_ComputerGraphicsCode/buildVCPkg/output.png" "$env:USERPROFILE\Downloads\output.png"

# Running Final project gold renders on akka
1. cd buildVCPkg
2. cmake --build . --config Release --target mainCode
3. ./src/mainCode "../renderlib/.inputs/mesh/mwah 177/raytracer/views/11-classroom-wide.json" output.png
4. On your own computer run this to download
5. scp "nel13942@akka.d.umn.edu:graphics/CS4212_ComputerGraphicsCode/buildVCPkg/output.png" "$env:USERPROFILE\Downloads\output.png"
6. Although scene 11 is my official final render, any of the scenes 01 through 14 will provide different views of the same room and different items