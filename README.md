# Color Wheel Stepper Controller

This repository contains the hardware and firmware files required to create a color wheel motor controller. 

Color wheels are rotating acyrlic turntables used in creating artistic light displays. This version is designed with live performance in mind, including a bracket to mount to mic stands

There are much cheaper solutions, but this was built with parts (mostly) on hand from a retired 3D printer, and offers better controls than existing solutions.

The Arduino sketch is located in the ```stepper``` directory.

Files for 3d printing the motor mount and controller housing is located in the ```hardware``` directory. See photos below. 

![Demo 1](assets/img1.jpg)
![Demo 2](assets/img2.jpg)
![Demo 3](assets/img3.jpg)

Notice that in these demonstration photos, the motor mount is secured to the mic clip rather than directly to the pole as the design intended. This was a happy accident, and probably won't work across different clips/brands.

## BOM
Assume part quantity of one unless otherwise noted.

- NEMA 17 stepper motor
- DRV8825 stepper motor driver
- Stepper motor driver expansion board (not required, but will simplify wiring, soldering, and/or crimping)
- Arduino-friendly dev kit (I use an ESP32, but any small-ish form factor board should work) 
- 12mm buttons x3
- 12-24 VDC PSU
- 12-24V to 5V buck converter
- power switch
- 60 tooth gt2 pully, 5mm bore
- 20 tooth gt2 pully, 5mm bore
- 168mm closed loop gt2 belt
- 625-2RS bearing x2
- 5mm x 75mm steel rod

## Assembly and Tuning

Assembly notes will be expanded in the future, but I've included several tips below for now.

- Prior to assembly, use your chosen PSU to power the buck converter and probe its voltage output. Turn the screw potentiometer until you read ~5V.
- Wire the power switch such that it breaks power output from the buck converter to the dev board. In the event that you change the PSU voltage, this allows for tuning of the buck converter output without frying the dev kit.
- Solder wires to button prior to mounting into the enclosure. Once mounted, trim to length and solder to the dev board.

