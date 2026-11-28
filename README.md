# Digital PLL Simulator

## Description

Digital PLL Simulator is a C-based project that
demonstrates phase and frequency tracking using a
digital phase-locked loop.

It implements a phase detector, PI loop filter,
and numerically controlled oscillator (NCO).

The project estimates the input signal phase and
frequency through a digital feedback mechanism.

## Features

- Digital phase detection
- PI loop filter implementation
- NCO phase generation
- Frequency estimation
- Phase wrapping
- Input parameter validation
- Modular C programming
- Test case implementation

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Build Tool: Make
- Mathematics Library: math.h

## Repository Structure

Digital-PLL-Simulator/
│
├── src/
│   ├── main.c
│   ├── algorithm.c
│   └── utilities.c
│
├── include/
│   └── project.h
│
├── tests/
│   └── test.c
│
├── data/
│   ├── sample_input.txt
│   └── sample_output.txt
│
├── docs/
│   └── working_principle.md
│
├── README.md
└── Makefile
|__ LICENSE

## Working Principle

The Digital PLL Simulator works by synchronizing the
output phase and frequency with an input reference signal.

1. **Phase Detection:** Compares the input phase with
   the estimated output phase and calculates the phase error.

2. **PI Loop Filter:** Processes the phase error using
   proportional and integral control to generate frequency correction.

3. **Frequency Estimation:** Calculates the updated
   frequency using the nominal frequency and correction values.

4. **Numerically Controlled Oscillator (NCO):**
   Updates the output phase based on the estimated frequency.

5. **Feedback Process:** Repeats the process for each
   input sample to track phase and frequency variations.

### Mathematical Equations

- Phase Error: e[n] = wrap(θ_input - θ_output)
- Integral Control: I[n] = I[n-1] + Ki × e[n] × Ts
- Frequency Estimate: f_est = f_nominal + I[n] + Kp × e[n]
- Phase Update: θ_output = wrap(θ_output + 2π × f_est × Ts)

### Result

The simulator displays the input phase, estimated PLL
phase, phase error, and estimated frequency. It demonstrates
the basic operation of digital phase and frequency tracking.

## Compilation

Clone the repository:

git clone https://github.com/your-username/Digital-PLL-Simulator.git

Navigate into the project:

cd Digital-PLL-Simulator

Compile the project:

make

## Execution

Run the simulator:

make run

Alternatively:

./pll_simulator data/sample_input.txt

## Run Tests

Compile and execute test cases:

make test

## Sample Input

1000.0 50.0 20.0 5.0
12
0.000000
0.314159
0.628319
0.942478
1.256637
1.570796
1.884956
2.199115
2.513274
2.827433
3.141593
3.455752

## Sample Output

The simulator displays:

- Input phase
- Estimated PLL phase
- Estimated frequency
- Final frequency estimate

For the provided sample, the estimated
frequency is approximately 50 Hz.

## Applications

- Digital communication systems
- Frequency synchronization
- Carrier recovery
- Signal processing
- Wireless communication
- Clock synchronization

## Scope

- The project provides a foundation for understanding digital PLL operation, phase detection, and frequency estimation using C programming.
- It can be further developed to study signal synchronization, phase error correction, and frequency tracking in digital signal processing applications.

## Limitations

- The simulator processes predefined phase samples rather than continuous real-time signals.
- It does not include hardware-based PLL circuit implementation.
- Noise and interference effects are not considered in the current model.
- PLL performance depends on properly selected proportional and integral gain values.
- The simulator uses a simplified PI loop filter and does not support advanced PLL architectures.
  
## Author
Sainath Reddy

## Language
C Programming language

## Domain
Electronics and Communication Engineering(ECE)

## License
Released under the MIT License.see LICENSE
