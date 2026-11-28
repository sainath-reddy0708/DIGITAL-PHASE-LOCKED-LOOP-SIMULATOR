#ifndef PROJECT_H
#define PROJECT_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define TWO_PI (2.0 * PI)

typedef struct {
    double sample_rate;
    double nominal_frequency;
    double proportional_gain;
    double integral_gain;

    double phase;
    double integrator;
    double estimated_frequency;
} PLLState;

double wrap_phase(double phase);

int validate_config(double sample_rate,
                    double nominal_frequency,
                    double kp,
                    double ki);

int pll_init(PLLState *pll,
             double sample_rate,
             double nominal_frequency,
             double kp,
             double ki);

double pll_step(PLLState *pll, double input_phase);

#endif
