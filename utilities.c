#include "project.h"

/* Wrap phase into the range [-PI, PI] */
double wrap_phase(double phase)
{
    phase = fmod(phase + PI, TWO_PI);

    if (phase < 0.0)
        phase += TWO_PI;

    return phase - PI;
}

/* Validate PLL configuration */
int validate_config(double sample_rate,
                    double nominal_frequency,
                    double kp,
                    double ki)
{
    if (sample_rate <= 0.0)
        return 0;

    if (nominal_frequency <= 0.0)
        return 0;

    if (nominal_frequency >= sample_rate / 2.0)
        return 0;

    if (kp < 0.0 || ki < 0.0)
        return 0;

    return 1;
}
