# Automated Garden Irrigation

This was my first-year design project (Jan - Apr 2024). Our client was Engineers Without Borders, who run a community garden where everything was being watered by hand. We had to come up with a way to keep the plants watered without someone doing it every day, and it had to fit in the garden boxes they already had.

I was Head of Communication on a team of five, and I built the prototype: the circuit, the code, and the sensor calibration.

![Prototype](images/prototype.jpg)

## How it works

There's a soil moisture sensor in the soil hooked up to an Arduino. Every 10 seconds the Arduino checks the reading, and if the soil is too dry it turns on a small pump through a relay for 3 seconds. After watering it waits 30 seconds so the water can soak in before it checks again.

Parts I used:
- Arduino Uno
- Soil moisture sensor
- Relay module
- Small DC water pump + tubing
- AA battery pack for the pump

Wiring:

| Arduino | Goes to |
|---|---|
| A0 | Sensor output |
| D3 | Relay IN |
| 5V / GND | Sensor and relay power |
| Relay COM / NO | Pump + battery pack |

## Full design

![System design](images/system-design.jpg)

The prototype was a small version of this. The full design has a sensor in every bucket, a control box with a battery and PCB, and water bags hung above the buckets that drip water down through tubes and valves.

## Figuring out when to water

This was the part I spent the most time on. You don't want to just pick a random number, because:
- too much water (above **field capacity**) and the soil can't hold it
- too little (below the **wilting point**) and the plant can't get water out at all

Most irrigation guides say to water once the plant has used up its **MAD** (management allowable depletion), which is different for each crop.

First I tested the sensor in normal garden soil (loam):

| Soil | Reading |
|---|---|
| Fully wet | 400 |
| Fully dry | 270 |

Loam has a field capacity of 25% and a wilting point of 13%, which worked out to readings of about 300 and 280. We used beans, which have a MAD of around 50%, so:

```
threshold = 300 - 0.5 * (300 - 280) = 290
```

The pump turns on whenever the reading drops below 290. To use it for a different plant you just change the MAD value in the code (carrots are 35%, cabbage is 45%).

## Code

Everything is in `firmware/soil_moisture_controller/soil_moisture_controller.ino`. The calibration numbers and MAD are at the top so they're easy to change.

## If I did it again

- Use a capacitive sensor, since the cheap ones corrode and get less accurate over time
- Add a potentiometer so you can adjust the threshold without re-uploading code
- Add an ESP8266 so you can check moisture and get refill alerts over Wi-Fi
- Actually run it for a full growing season

## Team

Ipshita Karmakar, Runing, Shuhan, Naisha Shah, Nirmal Arunkumar
