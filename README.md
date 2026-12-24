## Vision Guided mechatronics Sorting system

Real time cyber-physical sorting prototype, that distinguishes between banana coloured objects and non-banana coloured objects using computer vision

Circuit simulation : [https://wokwi.com/projects/484316021198833665
](url)

## System architecture

'Webcam Feed' - 'Python + Opencv' - 'Serial bridge (pyautogui)' - 'Arduino Uno' - 'Servogate and LEDs'

-Vision and Decision ('webcam_detector.py'): Uses Opencv and Numpy to convert BGR video frames to HSV color space, to target pixels and classify objects
-Communication Bridge ('PyAutoGUI'): Handles the entry of signals to the monitor box from the webcam_detector.py
-Hardware Actuation ('arduino_sorter.ino'): Written in Arduino C++, reading incoming serial bytes to drive a servo motor alongside visual LED status


## Project Structure

'webcam_detector.py' - Python computer vision script and serial trigger bridge
'arduino_sorter.ino' - Embedded C++ firmware for PMW servo actuation and LED feedback
'demo.mp4 - screen recording demonstrating live object switching and hardware response

## How to run locally
1. Open [https://wokwi.com/projects/484316021198833665](url) and click start simulation
2. Install the required modules:
     ```bash
     pip install opencv-python numpy pyautogui
     ```  
4. Run the vision script:
    ```bash
    python webcam_detector.py
    ```

5. During the 3-second startup delay, click inside Wokwi's **Serial Monitor** input field. Hold up an object (e.g., a yellow banana peel) vs. an open hand to actuate the gate.

## Problems I faced

1. It was a pain to relearn how Arduino worked, I had forgotten how to connect new parts to the main component and had to watch tutorials. Upside was the memory was refreshed
   
3. Tried to use Google teachable machine to train my models (originally and open hand and a banana) but upon exporting their files, the code wouldn't run in pycharm, so I had to use AI to find an alternative route/easier one. This led me to just use Arduino uno, then connect copy the code to pycharm so as to have it near my webcam code and make it way easier. From now on, I will stick to Arduino, but at lleast in the process I learnt how to make a new directory in pycharm instead of having all my project files mixed up.
   
4. Having to reinstall Opencv everytime I failed and even installing two conflicting versions Numpy which prevented the code from working eventhough it was all good to go. Now I will ensure I have all the steps chronologically marked down before attempting to finish a project or move forward with it, instead of always doing a frustrating back and forth with AI.
 
