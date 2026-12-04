# Non-Blocking Plant Monitor 🌱

This is the improved version of my plant thirst detector. It does the
same job, checking how wet the soil is and warning when it's dry, but
now the board never freezes while it waits, and the warning light
blinks instead of staying on.

## Why I changed it
The old code used `delay(1000)`. That makes the board stop and do
nothing for a full second. During that time it can't check anything
else or react to anything.

Now there is no `delay()` anywhere. The board loops very fast and
keeps asking the clock, "Has enough time passed yet?" Only when the
answer is yes does it do the next job.

## Two jobs at different speeds
| Job | How often |
|---|---|
| Check the soil and print the numbers | every 1 second |
| Blink the light while the soil is dry | every 0.25 seconds |

With `delay()`, the light couldn't blink faster than the soil check.
Now both run side by side, each at its own speed.

## How the timing works
- The Arduino has a built-in hardware timer that counts milliseconds
  from the moment it starts. The code reads it with `millis()`.
- Each job remembers when it last ran. When enough time has passed,
  it runs again and updates that time.
- Adding the interval to the last time (instead of copying the
  current time) stops tiny delays from piling up, so the timing stays
  accurate.
- The check `now - lastTime` still works when the timer counter
  starts over after about 50 days, so the code won't break on a
  long run.

## What I used
- An Arduino Uno
- A soil moisture sensor
- A small light (LED)
- A 1 kΩ resistor
- A few wires

## How it's connected
![Wiring diagram](wiring-diagram.png)

- Sensor power pin → 5V
- Sensor ground pin → GND
- Sensor signal pin → A0
- The bent leg of the light → the resistor → pin 8
- The straight leg of the light → GND

## How it works
1. Every second, the board reads the sensor and turns it into a
   number from 0 to 100.
2. If the number is below 30, the soil is dry.
3. While the soil is dry, the light blinks four times a second.
4. When the soil is wet enough, the light stays off.
5. The numbers are also printed on the Serial Monitor.

## Choices I made
- **`millis()` instead of `delay()`:** it lets the board do two
  things at once without freezing.
- **1 second for the sensor:** soil changes slowly, so this is
  plenty.
- **Blinking for "dry":** a blinking light is easy to notice and
  clearly shows the second job running at its own speed.
- **30 as the dry line and 876 as the top reading:** same as before.
  The 876 is the highest reading in the simulator, so a real sensor
  may need a different number.

## How to try it
- **Online:** paste `moisture_led_nonblocking.ino` into a Tinkercad
  circuit and press Start Simulation. Drag the sensor's slider
  towards dry and the light should start blinking while the numbers
  keep printing once a second. Drag it back and the light stops.
- **For real:** open the file in the Arduino program and upload it
  to your board.
