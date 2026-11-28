# Working Principle of Digital PLL Simulator

## 1. Introduction

A Digital Phase-Locked Loop (PLL) is a feedback
system used to synchronize the phase and frequency
of an output signal with an input reference signal.

## 2. Main Components

The Digital PLL consists of three major components:

### Phase Detector
Compares the input signal phase with the estimated
output phase and calculates the phase difference.

### PI Loop Filter
Processes the phase error using proportional and
integral control to calculate the frequency correction.

### Numerically Controlled Oscillator (NCO)
Generates the updated output phase using the
estimated frequency.

## 3. Working Process

1. Read the input signal phase samples.
2. Initialize the PLL parameters.
3. Calculate the phase difference.
4. Wrap the phase error into the range [-PI, PI].
5. Process the error through the PI loop filter.
6. Calculate the estimated frequency.
7. Update the NCO output phase.
8. Display the estimated phase and frequency.

## 4. Mathematical Equations

### Phase Detector

e[n] = wrap(theta_input[n] - theta_output[n])

### Integral Controller

I[n] = I[n-1] + Ki * e[n] * Ts

### Frequency Estimation

f_est[n] = f_nominal + I[n] + Kp * e[n]

### NCO Phase Update

theta_output[n+1] =
wrap(theta_output[n] + 2 * PI * f_est[n] * Ts)

Where:

- e[n] = Phase error
- Kp = Proportional gain (Hz/rad)
- Ki = Integral gain (Hz/(rad.s))
- Ts = Sampling period
- f_est = Estimated frequency
- PI = Mathematical constant

## 5. Applications

- Digital communication systems
- Frequency synchronization
- Signal processing
- Carrier recovery
- Wireless communication
- Clock synchronization

## 6. Conclusion

The Digital PLL Simulator demonstrates phase and
frequency synchronization through a digital feedback
system. It helps understand phase detection, PI
control, and NCO operation using C programming.
