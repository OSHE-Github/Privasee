# Privasee

<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/60caeeb4-98bb-447c-a831-773961aaa1b1" />
<img width="252" height="228" alt="image" src="https://github.com/user-attachments/assets/1a711cd9-5822-4293-a837-f769003cfcc8" />

Privasee is a low-cost, portable hidden-camera detection system developed.

The goal of Privasee is to provide users with an accessible way to inspect environments such as hotel rooms, Airbnb rentals, and other private spaces for potentially hidden cameras. While doing this havign a total unit price of **TODO UPDATED**

The system investigates multiple detection techniques, combining infrared (IR) sensing, radio frequency (RF) detection at 2.4 GHz, and wireless network packet analysis at 2.4 GHz and 5 GHz to identify devices and signals that may be associated with hidden cameras.

# Current State
<img width="801" height="538" alt="image" src="https://github.com/user-attachments/assets/a8111454-a73f-4e49-a4fb-f4e32a97b7c9" />
**TODO UPDATE IMAGE ABOVE**

**TODO PUT PCB IMAGE ON GITHUB**

The current prototype includes:
  - IR Detection 
  - RF detection
  - WiFi Download and Upload speed monitoring 

  The system operates as a standalone or works with a laptop or battery pack.
  
# Features TBD -- JUST PASTED IMAGES OFF THE STATES FOR NOW -- WILL HAPPEN SOONTM

## Operation Cases
### Start Messages 
- Displays proper power on
- Let's user know the device will set up.
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/d26e9a01-51cf-4dfc-a3fb-acd5e7fc6a40" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/e4cc9d02-187c-48c2-af30-426bda059f2a" />

### SD Card initalization
- Checks if SD Card is connected
- If SD card is connected create a log file
- If SD card is not, also informs the user
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/e5750883-82e9-46c9-bb2b-dd88bac84269" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/2bfddc36-5be2-4c4e-b5d5-f15e83342bc1" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/69990372-eb28-4369-b103-ee6dc0a704e2" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/57ec2821-c24e-463f-a7cd-ccae37d9c602" />

### IR Calibration
- Calibrates IR to a base line treshold
- Requires a constant light source or no IR pulses throughout the light or that will throw an error.
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/927ca79b-a0fa-4b88-828e-9d8f8f1212f7" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/b2700ef6-339d-4b8d-91b5-f6796dce18f3" />

### Wait for user to run
- Press button on board to continue
- If no press its just waiting
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/bb32456d-a860-4cb0-848f-9c5ad636ac87" />

### IR operations
- Displays if an IR pulse is connected
- If a pulse is connected, Displays the IR pulse and the baseline to the user
- If the pulse is not detected displays previous screen
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/897442b1-a7d2-4803-b123-d14afc7d7126" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/9ded2228-b4c1-4246-849e-c3c5d6c4d653" />
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/26438e93-6938-48a8-a8f9-325a63ff0927" />

### RF Operatins
- Displays the RF value detected
- If no RF is detected displays previous screens.
<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/9e591016-31a5-4cb7-856d-df93f5927581" />

![Uploading image.png…]()


# Detection Methods
## Infared Detection
### Overview
  <img width="400" height="255" alt="image" src="https://github.com/user-attachments/assets/41054f2c-8e92-46ab-bc5c-76b67a3bffbe" />

Many imaging and sensing systems make use of infrared (IR) light for active detection. While standard full-color cameras rely on visible light, some systems emit IR pulses and measure their reflection to detect objects or changes in the environment. Other systems, such as thermal imaging, instead detect existing heat sources and do not require emitted signals.

This circuit focuses on detecting active IR pulses from an external source.

Using the logic shown in the diagram above, the system monitors for the presence of an incoming IR signal and responds when a valid pulse is detected.

The circuit below implements this detection mechanism. An IR sensor (photodiode or phototransistor) converts incoming infrared light into an electrical signal. This signal is then conditioned and amplified so it can be evaluated against a threshold.\

When the detected signal exceeds this threshold:
  - The circuit switches states
  - A control response is triggered
  - A buzzer is activated to indicate detection

This design allows the system to reliably detect IR pulses and convert them into a clear, real-time output signal. When integrated with a larger control loop, it can be used as an input for more complex sensing or decision-making systems.
  
  <img width="576" height="395" alt="image" src="https://github.com/user-attachments/assets/b2910b5c-a2af-43c0-b7f1-1f32abce7de4" />

  ### Known issues (IR)

  - Other IR Pulses such as a IR trigger off a remote, pointer, or other IR devices
  - Calibrating under an IR pulse

## Radio Frequency
  Radio Frequency (RF) was chosen due to increasing amount of cameras connecting to Wifi. While connected to WiFi, cameras can capture vidoo and trasmit it. This makes it detectable for as it 
  emits oscilalitng EWF waves that can be picked up. For this semester of the project, the prototype aims to target active cameras transmitting over 2.4GHz.

  <img width="454" height="462" alt="image" src="https://github.com/user-attachments/assets/0c2b6646-c3a5-4613-9b5b-eb8f44e73486" />

### Antenna
  In order to start detecting signal a proper antenna is needed. The antenna will be responsible for picking up wifi signals that devices emit. In this case, the antenna must tuned to a
  resonance frequency of 2.4GHz. With proper tuning, the antenna will pick up these wifi signals more efficiently and this will result in a higher AC voltage.

### Diode Rectification
  Achieving high AC voltage make it much easier to amplify and notice difference in detection. A limiting factor of this AC voltage is that it is operating at 2.4GHz which is much more than
  what the LM358 can support. To amend this, a BAT41 diode was used to help rectify the AC voltage into DC voltage. Advantages of this include readable and processable voltage by the Op amp.
  Downsides of this diode involve voltage drops which results in a weaker signal. A capacitor and resistor is needed in parallel with the rectified diode voltage output in order to “hold” the
  DC voltage so it can be amplified by the OP Amp.

### Amplfication
  As mentioned earlier, amplification is needed to help create a more readable voltage. This it utilizing an LM358 Op amp in a non-inverting configuration. 
  
  <img width="743" height="458" alt="RF Results" src="https://github.com/user-attachments/assets/89dfeb80-50a0-4d19-bc6f-934acf357de4" />

## MAC Address Reading
Many hidden cameras will connect to the internet to upload the videos/pictures they capture. The ESP32's built in WiFi Promiscuous mode can be used to capture packet information and do further analysis on packets in the area. This system only uses information available in IEEE 802.11 packet headers, such as the sending MAC address and data segment length. The ESP32 will also take an RSSI (Received Signal Strength Indicator) measurement when the packet is received. This data helps seperate each packet by a unique device identifier, and enables tracking of the changing signal stregth over time.
The ESP is unable to differentiate between device types by using this information, limiting this features ability to identify hidden cameras. Though this is the case, the MAC addresses and RSSI can be used to located devices in the area that are connected to the internet. 

# Tools Used

### Software
  Arduino IDE  
  Python  
  KiCad  
  OnShape  
  Git Desktop  

### Hardware
  Solder Iron Station  
  Wire Cutters  
  Wire Crimpers  

# Assembly Instructions

## RF

### Antenna
The SMA mount will be used as basis for the ground plane
Cut two lengths of copper wire to 33mm  
Cut longer than intended length adjustments/tuning can be made afterwords  
Solder one length of the copper wire to the signal pin forming a 90 degree angle  
Solder another length to the SMA mount leg pointing in the opposite direction of the signal pin  

### Board Assembly
Using the schematic for RF assemble the parts on to the protoboard  
Minimize amount of solder used components connecting into V+  
This includes the antenna, BAT41 diode, 1nF capacitor, 1Mohm resistor, and LM358 Op amp  

# Other catagories

### RF Flaws
A big issue with the RF side of this project revolved around a poor testing environment. The testing environment of RF was near an oscilloscope scope which constantly emitted EMF waves. These radiating waves from the oscilloscope cause the antenna on the breadboard to pick up a much stronger signal that what was expected on a 2.4ghz band. This error was caught later on in the semester and resulted in a more rushed prototype of what is currently featured above. While the concept of RF detection is proved, there are underdeveloped areas of RF which include antenna creation and op amp gain. Additionally factors such as parasitic capacitance and type of boards used were not analyzed as well.

The current graph shows some post error data of the current prototype. While this does display a correlation of RF being detected, the gain actual gain is really low. This is mainly due to the BAT41 diode used which did rectify the voltage but resulted in a 0.3V drop. Due to passive antennas not outputting much voltage, there was not a large amount of rectified voltage to be amplified by the op amp. 

#Appendex
- [Bill of Materials (BOM)](Documentation/BOM.md)


# Refrences
[1] “IR cameras - how they work and how to use them,” Sensorland.com, 2026. https://www.sensorland.com/HowPage105.html (accessed Apr. 20, 2026).

‌

