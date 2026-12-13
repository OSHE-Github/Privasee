# Bill of Materials (BOM)

This Bill of Materials summarizes all components required to assemble the Privasee Device.

---

## Main Board Module

| # | Part Name            | Individual Cost | QTY | Total Cost | Link |
| - | -------------------- | --------------- | --- | ---------- | ---- |
| 1 | ESP32-C6 Dev Board   | $8.00           | 1   | $8.00      | https://www.digikey.com/en/products/detail/espressif-systems/ESP32-C6-DEVKITM-1-N4/18667011 |
| 2 | Micro SD Breakout    | $7.50           | 1   | $7.50      | https://www.digikey.com/en/products/detail/adafruit-industries-llc/254/5761230 |
| 3 | Switch               | $0.36           | 1   | $0.36      | https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/SLW-129956-4A-RA-N-D/24399223 |
| 4 | 3.3V Buck Booster    | $3.12           | 1   | $3.12      | https://www.digikey.com/en/products/detail/dfrobot/DFR0568/9559258 |
| 5 | AA Battery Holder    | $1.80           | 1   | $1.80      | https://www.digikey.com/en/products/detail/mpd-memory-protection-devices/BC2AAW/2190080 |

**Subtotal: $20.78**

---

## RF Module (parts are updated but not the prices for some components [Digikey orders page was broken]. Other info is updating link from 3.3v to 5v boost converter)

| # | Part Name         | Individual Cost | QTY | Total Cost | Link |
| - | ----------------- | --------------- | --- | ---------- | ---- |
| 1 | Antenna Mount     | $4.92           | 1   | $4.92      | https://www.digikey.com/en/products/detail/vishay-dale/CRCW0603100RFKEA/1174554 |
| 2 | 2.4GHz Antenna    | ~$3.00          | 1   | ~$3.00     | https://www.digikey.com/en/products/detail/inventek-systems/W24-ASMA-M/4959494 |
| 3 | .22pf Capacitor   | $0.10           | 1   | $0.10      | https://www.digikey.com/en/products/detail/murata-electronics/GJM1555C1HR22BB01D/11618388 |
| 4 | 9.1nF Inductor    | $0.12           | 1   | $0.12      | https://www.digikey.com/en/products/detail/murata-electronics/LQW15AN9N1H00D/2594969 |
| 5 | 4.7pF Capacitor   | $0.10           | 1   | $0.10      | https://www.digikey.com/en/products/detail/murata-electronics/GJM1555C1H4R7CB01D/702293 |
| 6 | BAT15 Diodes      | $0.48           | 2   | $0.96      | https://www.digikey.com/en/products/detail/infineon-technologies/BAT1502ELE6327XTMA1/5959844 |
| 7 | 3nF Capacitor     | $0.10           | 1   | $0.10      | https://www.digikey.com/en/products/detail/stackpole-electronics-inc/CF14JT10K0/1741265 |
| 8 | 100k Resistor     | $0.10           | 1   | $0.10      | https://www.digikey.com/en/products/detail/stackpole-electronics-inc/CF14JT1K00/1741314 |
| 9 | 10k Potentiometer | $3.29           | 1   | $3.29      | https://www.digikey.com/en/products/detail/aries-electronics/14-0600-21/49895 |
|10 | 100 Resistor      | ~$5.00          | 2   | ~$5.00     | Lab Resource |

**Subtotal: ~$27.08**

---

## IR Module

| # | Part Name        | Individual Cost | QTY | Total Cost | Link |
| - | ---------------- | --------------- | --- | ---------- | ---- |
| 1 | Photodiode       | $2.49           | 1   | $2.49      | https://www.digikey.com/en/products/detail/advanced-photonix/PDB-C134F/480578 |
| 2 | 25Ω Resistor     | $0.10           | 1   | $0.10      | https://www.digikey.com/en/products/detail/stackpole-electronics-inc/MR3FT25L0/1650256 |
| 3 | 100Ω Resistor    | $0.10           | 1   | $0.10      | (N/A) |
| 4 | 1MΩ Resistor     | $0.10           | 1   | $0.10      | (N/A) |
| 5 | LM358 Op Amp     | $0.99           | 1   | $0.99      | https://www.digikey.com/en/products/detail/texas-instruments/LM358N-NOPB/6264 |

**Subtotal: $3.78**

---

## Total Summary

| Category   | Cost      |
| ---------- | --------- |
| Main Board | $20.78    |
| RF Module  | ~$27.08   |
| IR Module  | $3.78     |

### **Estimated Total Cost: ~$51.64**

---

## Notes

- RF subtotal corrected and expanded for missing components
- BAT41 diode quantity updated to match total cost
- Standardized resistor pricing where missing
- All links preserved for sourcing and procurement
