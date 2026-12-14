# Privasee

<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/60caeeb4-98bb-447c-a831-773961aaa1b1" />
<img width="252" height="228" alt="image" src="https://github.com/user-attachments/assets/1a711cd9-5822-4293-a837-f769003cfcc8" />

Privasee is a low-cost, portable hidden-camera detection system designed to help users inspect private environments such as hotel rooms, Airbnb rentals, and other temporary accommodations.

The project combines multiple detection techniques to identify potential indicators of hidden cameras, with an emphasis on affordability, portability, and accessibility.

Estimated Unit Cost: $61.49


# Current State
<img width="1113" height="761" alt="image" src="https://github.com/user-attachments/assets/4307d8c7-8520-416a-a2bc-6603f74945da" />

<img width="741" height="840" alt="image" src="https://github.com/user-attachments/assets/2bb62b6f-0da0-407e-af28-a0b9a19ca91e" />

The system investigates three detection approaches:

  - Infrared (IR) Detection: Identifies infrared light pulses that may originate from cameras using IR illumination.
  - Radio Frequency (RF) Detection: Detects RF energy in the 2.4 GHz frequency band, which is commonly used by Wi-Fi and Bluetooth devices.
  - Wi-Fi Monitoring (Experimental): Investigates network activity through upload and download speed measurements across 2.4 GHz and 5 GHz networks.

  The system operates as a standalone or works with a laptop or battery pack.
  
# Features & Screen States

Moved into [Operations.md](https://github.com/OSHE-Github/Privasee/blob/main/Documentation/Opperations.md) in documentation


# Detection Methods
## Infared Detection
### Overview
  <img width="400" height="255" alt="image" src="https://github.com/user-attachments/assets/41054f2c-8e92-46ab-bc5c-76b67a3bffbe" />

Many imaging and sensing systems make use of infrared (IR) light for active detection. Some systems emit IR pulses and measure their reflection to detect objects or changes in the environment. THis circuit is looking for an IR pulse and reading how strong the symbol is.

Using the logic shown in the diagram above, the system monitors for the presence of an incoming IR signal and responds when a valid pulse is detected.

The circuit below implements this detection mechanism. An IR sensor (photodiode or phototransistor) converts incoming infrared light into an electrical signal. This signal is then conditioned and amplified so it can be evaluated against a threshold.\

When the detected signal exceeds this threshold:

The circuit switches states, A control response is triggered
  - A buzzer is activated to indicate detection
  - The screen reflects the IR value
  - The user can then deduce if there is a active IR pulse in the area, representign a camera.

This design allows the system to reliably detect IR pulses and convert them into a clear, real-time output signal. When integrated with a larger control loop, it can be used as an input for more complex sensing or decision-making systems.
  
  <img width="576" height="395" alt="image" src="https://github.com/user-attachments/assets/b2910b5c-a2af-43c0-b7f1-1f32abce7de4" />

  ### Known issues (IR)

  - Other IR Pulses such as a IR trigger off a remote, pointer, or other IR devices
  - Calibrating under an IR pulse

## Radio Frequency
  Radio Frequency (RF) was chosen due to increasing amount of cameras connecting to Wifi. More specifically, the 2.4GHz band is chosen since it is easily accessible. Additionally. Bluetooth a
  operates on this band making bluetooth compatible devices detectable.

  Similar to IR, the intended purpose of this circuit is to output a DC output when a threshold is reached. Primarily, the diodes of the circuit serve to rectify the incoming AC signal of the 
  RF device. On negative half cycles, the signal is rectified by D2 and stored in C2. On the positive half cycle, the incoming signal as well as charge stored in C2 is passed through D1 which
  results in the DC output.

  Recommended range for this device is <3 feet. This helps identify if a wifi emitting device is nearby. Range/power detection is adjustable via potentiometer.
  
  <img width="1066" height="499" alt="Privasee_RF_Kicad_Schematic" src="https://github.com/user-attachments/assets/b4664c03-1e74-442a-bfa0-9c8f7a985263" />

### Antenna
  In order to start detecting signal a proper antenna is needed. The antenna will be responsible for picking up wifi signals that devices emit. In this case, the antenna used was a 2.4Ghz 
  monopole antenna that can be attached to an SMA mount. The circuit is also centered around a 50 ohm impedance antenna.

### Component selection
  All RF components of the circuit before rectification are SMD 402 size. Due to parasitics with bigger components/traces, this size factor was chosen as it can be soldered by hand. 
  
### Diode Rectification
  Didoes that were chosen were BAT15s. These are more than capable of handling a 2.4Ghz signal. Even though the incoming AC signal is weak compared to a standard diode turn on voltage 
  (EXA 0.3V), the AC signal operated within the squared law region of the diode which allows the signal to pass.

### Amplification
  A potentiometer was added to adjust voltage gain values. Amplification can theoretically be from 1-100x of the DC output of the RF circuit but won't exceed the op amp's capabilities (VCC is 
  powered by 3.3V. The primary function of this potentiometer helps adjust the range of wifi detection.

  <img width="528" height="509" alt="image" src="https://github.com/user-attachments/assets/aeb396d7-7fc4-470c-a507-85707dff2401" />
  
### Known Issues
  -Multiple Wifi devices in close proximity to each other will make it hard to determine a specific device within range.
  -2.4Ghz also includes anything within the frequency range including microwaves and bluetooth smart devices.
  -Devices connected via Ethernet/physical connections cannot be detected.
  
## WiFi Reading (2.4GHz and 5GHz)\
### Overview
- Looks at Upload and Download speed across the network
- Reports the Download and Upload based off the following formulas.
<img width="685" height="393" alt="image" src="https://github.com/user-attachments/assets/d94b4e09-6719-4d91-8547-f9baefcbcb36" />

### WIFi Flaws
- Randomly stopped working and causing a bootloop
- Resoures say power issue, tried different power sources and different cabals, no luck.
- Has been left out of the final version for unexplanable behavior

# Tools Used

### Software
  Arduino IDE  
  Python  
  KiCad  
  OnShape  
  Git Desktop  
  QSpice simulation

### Hardware
  Solder Iron Station
  Wire Cutters  
  Wire Crimpers  

# Assembly Instructions
  Kicad project file under the PCB folder includes schematic and PCB. Besides the RF portion of the board, most components featured on the board can be soldered with an iron. Particularly for
  the ESP32, pin headers are recommended. Power switch of the board require two wires from the pads to the legs of the powerswitch. Wires are also used to connect the LCD to its corresponding
  pins on the 12 pin connector. Hot glue/adhesive may be used to secure battery holder within case.

### RF Specific
-Recommended to solder SMD 402 components first before the mount to give ample space
-Minimize amount of solder used when connecting components. More solder can result in more parasitic capacitance
-Thermal paste/hot air gun method is preferred 

<img width="741" height="840" alt="image" src="https://github.com/user-attachments/assets/2bb62b6f-0da0-407e-af28-a0b9a19ca91e" />

# Other catagories

#Appendex
- [Bill of Materials (BOM)](Documentation/BOM.md)


# Refrences
[1] “IR cameras - how they work and how to use them,” Sensorland.com, 2026. https://www.sensorland.com/HowPage105.html (accessed Apr. 20, 2026).
[2] "Voltage Multiplier," ElectronicsTutorials, 2026. https://www.electronics-tutorials.ws/blog/voltage-multiplier-circuit.html (accessed Aug. 31, 2026).
[3] Mila. "RF PCB Design Guide: Layout, Stackup, Routing and Manufacturing Best Practices, " PCBWay, 2026. https://www.pcbway.com/blog/PCB_Design_Layout/RF_PCB_Design_Guide_Layout_Stackup_Routing_and_Manufacturing_Best_Practices_ff5bdf4f.html (accessed Sep. 9, 2026)

‌

