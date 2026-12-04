# Community Garden Irrigation Project Prototype

With a team of four other students, we designed an automated watering solution for the Engineers Without Borders (EWB) Community Garden Project. Their community garden was being watered by hand, so we designed a system to water the plants automatically. After finalizing the proposed design as a team, I led the design and implementation of a small-scale prototype for our final demonstration.

## Proposed design

DESIGN

The full design places one moisture sensor in each plant bucket and wires them to a control box with a battery and PCB. Water bags hang above the garden and feed each bucket through tubes and valves, so plants are only watered when their soil's moisture drops below a certain threshold.

![Design](img/design.jpg)

## Prototype

PROTOTYPE

To demonstrate to the functionality of our proposed design to the client, I built a small-scale prototype with one sensor and one pump.
**Components:** Arduino Uno, soil moisture sensor, relay module, DC water pump, tubing, AA battery pack, breadboard

![Prototype](img/prototype.jpg)

### Wiring

| Arduino pin | Connections |
|---|---|
| A0 | Soil moisture sensor output |
| D3 | Relay IN |
| 5V / GND | Sensor and relay power |
| Relay COM / NO | Pump and battery pack |

The pump runs on its own AA battery pack instead of the Arduino's 5V pin, since the motor can draw more current than the board can safely supply. The relay isolates the pump circuit and lets the Arduino switch it on and off with a digital pin.

## How it works

The Arduino reads a soil moisture sensor every 10 seconds. If the reading is below the threshold, it turns on a pump through a relay for 3 seconds, then waits 30 seconds for the water to spread through the soil before checking again.

### Code overview

The code used can be found in [`src/soil_moisture_controller.ino`](src/soil_moisture_controller.ino)'

- **Sensor reading:** takes 10 analog readings and averages them, since the raw sensor values can vary a lot
- **Threshold:** calculated at startup from calibration values, so it can be changed for different plants
- **Pump control:** short 3 second pulses with a 30 second wait, so the soil isn't overwatered before the sensor catches up
- **Serial output:** prints the moisture reading and pump status, which can be used for calibration and debugging
