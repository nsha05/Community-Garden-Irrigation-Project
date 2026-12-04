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

## How it works

Thr Arduino reads a soil moisture sensor every 10 seconds. If the reading is below the threshold, it turns on a pump through a relay for 3 seconds, then waits 30 seconds for the water to spread through the soil before checking again.

## Code

`firmware/soil_moisture_controller/soil_moisture_controller.ino`

## Next steps

- Switch to a capacitive moisture sensor, which lasts longer in wet soil
- Add a potentiometer so the threshold can be adjusted without reprogramming
- Add an ESP8266 for Wi-Fi monitoring

## Team

Ipshita Karmakar, Runing, Shuhan, Naisha Shah, Nirmal Arunkumar
