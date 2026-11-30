# RF Power Meter — 805 MHz

Arduino-based power meter built around the Analog Devices AD8317
logarithmic detector. Reads RF power and displays it in dBm and watts
on a 20x4 I2C LCD. Runs standalone on an 18650 cell.

Developed for a 100 W, 805 MHz RF power amplifier as part of
Senior Design II at UTRGV.

## Hardware

- AD8317 logarithmic detector (1 MHz – 10 GHz, 55 dB range)
- Arduino Nano (ATmega328P)
- 20x4 character LCD over I2C
- 18650 Li-ion cell with boost converter

## Calibration

Measured at 805 MHz against an HP E4433B signal generator,
least-squares fit over the linear region:

| Parameter | Value |
| --- | --- |
| Slope | −22.16 mV/dB |
| Intercept | 0.3172 V at 0 dBm |
| Verified range | −30 to −5 dBm at the detector |
| Accuracy | ±0.1 dB within that range |

The detector compresses above −5 dBm and the response folds back
above roughly +5 dBm, so the firmware flags anything above the
calibrated maximum as out of range rather than reporting a value.

## Warning

The AD8317 absolute maximum input is +12 dBm. External attenuation
must always be present between the amplifier and the detector.

## Files

- `rf_power_meter.ino` — firmware
