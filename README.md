# Smart LED System Using Arduino

I built this project to control four different sensors at the same time using an Arduino: Sound, Light, Motion, and Distance. My code continuously checks what these sensors detect in the room and turns on different LEDs to react instantly to the surroundings.

## What My Project Does

* **I made it react to sound**: When my microphone module hears a sound like a clap or music, I program two LEDs to flash instantly.
* **I built a night-light mode**: When I block the light sensor or make the room dark, my code turns on a dedicated light automatically.
* **I created a motion security feature**: My motion sensor watches for movement. I keep a standby light on when the area is clear, and it switches to a warning light the moment someone walks by.
* **I added distance radar tracking**: My ultrasonic sensor measures how far away objects are in centimeters. I light up one LED if an object gets closer than 10 cm, and a different LED if things stay far away.

## The Parts I Used

* **Arduino Board** 
* **Microphone Sensor** 
* **LDR / Photoresistor** 
* **PIR Sensor** 
* **Ultrasonic Sensor** 
* **7 LEDs** 
* **Resistors & Wires**

## How I Programmed the Logic

My code runs in a continuous loop, checking all four of my sensors one after the other, hundreds of times per second:

### 1. How I check sound 
I read the microphone value and subtract a quiet baseline number. If the final number is large, my code knows a sound happened and quickly blinks the sound LEDs.

### 2. How I check light
I read the light sensor value. If it drops below 300, my code assumes the room is dark and turns my night-light on. If the room is bright, it turns it off.

### 3. How I check motion
My motion sensor sends a simple HIGH or LOW signal to the Arduino. I switch between the two motion LEDs depending on this state.

### 4. How I check distance
I trigger my distance sensor to send out a sound wave and measure how long it takes to bounce back. I calculate this time into centimeters. If an object is less than 10cm away, my Close LED turns on.
