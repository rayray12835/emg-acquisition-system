# Surface EMG Acquisition System

A complete surface EMG system for forearm muscle activity that I designed and built for BME674 Biomedical Instrumentation at Toronto Metropolitan University (Winter 2026). It goes from gel electrodes on the skin, through a six stage analog front end, into an Arduino that lights a 5 LED bar graph for contraction strength and streams the signal over UART to a LabVIEW interface with a live waveform, FFT and RMS.

<p align="center">
  <img src="media/max-contraction-5-leds.jpg" width="560" alt="The breadboarded EMG system at maximum contraction with all five LEDs lit">
</p>

The full write up with the design math, safety analysis and results is in [emg-report.pdf](emg-report.pdf).

## Signal chain

| Stage | Part | What it does |
|---|---|---|
| Protection | 10 kΩ in series on each lead | Limits any fault current to 0.9 mA |
| Instrumentation amp | AD620, Rg = 100 Ω | Differential gain of 495 with high CMRR to reject 60 Hz |
| High pass | UA741, 10 kΩ and 100 µF | 0.16 Hz cutoff to block the electrode DC offset |
| Low pass | UA741, 10 kΩ and 100 nF | 159 Hz cutoff, also the anti aliasing filter |
| Level shifter | UA741 summing amp | Adds a DC bias so the bipolar signal fits the 0 to 5 V ADC |
| Digitizing | Arduino Uno, 10 bit ADC | LED bar graph on pins 2 to 6 and UART at 9600 baud |

The AD620 gain comes from G = 49.4 kΩ / Rg + 1, so Rg = 100 Ω gives 495. Together the two filters pass 0.16 to 159 Hz, which keeps most of the sEMG power while cutting the DC offset and high frequency noise.

## Patient safety

The whole analog side runs on two 9 V batteries as a ±9 V supply, so the person wearing the electrodes is never connected to wall power. The 10 kΩ series resistors cap the worst case current at 9 V / 10 kΩ = 0.9 mA, and the electrodes stay on the forearm, far from the heart.

## Firmware (`firmware/`)

Testing on a real muscle every time is slow, so I wrote sketches that inject a fake EMG signal into the electrode inputs and check the whole chain end to end. Pin 9 drives a PWM signal into the electrode + input, pin 10 holds the reference low, and A0 reads what comes out the other side.

- `sEMG_TestGenerator`: noisy bursts that cycle through rest, light, medium and hard contractions, 10 seconds each.
- `sEMG_SustainedTest`: the same four levels held steady, for tuning the LED thresholds.
- `sEMG_StepTest`: fixed PWM steps with each reading printed over serial, for checking the LabVIEW side.

## LabVIEW (`labview/`)

`sEMG_Acquisition.vi` reads the serial stream through NI VISA, parses each value and shows three things: a waveform chart in the time domain, an FFT from the Spectral Measurements VI, and a sliding RMS as a single number for contraction strength.

<p align="center">
  <img src="media/labview-block-diagram.png" width="640" alt="LabVIEW block diagram">
</p>

## Results

| Rest | Contraction | FFT |
|---|---|---|
| <img src="media/resting-0-leds.jpg" width="260"> | <img src="media/labview-contraction.png" width="260"> | <img src="media/labview-fft.png" width="260"> |

At rest the waveform is flat and no LEDs are on. As the contraction gets stronger the signal grows and more LEDs light, up to all five at maximum.

## Debugging

The first full build saturated the ADC. I traced it with the oscilloscope to an open feedback path in one of the filter stages and a split supply rail that wasn't bridged, fixed both with continuity checks, and the signal came back into range.

<p align="center">
  <img src="media/forearm-demo.jpg" width="360" alt="Lab demo with gel electrodes on the inner forearm">
</p>
