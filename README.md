# Automatic-Lighting-Stairs
Automatic lighting stair using arduino and IR sensors

Below are the breadboard wiring:

IR Sensor      	Arduino Pin
Bottom IR        OUT	D2  (Down)
Top IR           OUT	D3  (Up)
Both VCC         5V
Both GND         GND

LED (Step)	    Arduino Pin
LED 1            (bottom)	D8
LED 2	           D9
LED 3	           D10
LED 4	           D11
LED 5           (top)	D12

LED wiring:
Long leg (anode) → resistor → Arduino pin
Short leg (cathode) → GND
