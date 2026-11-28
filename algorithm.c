#include "project.h"

/* Initialize Digital PLL */
int pll_init(PLLState *pll,
             double sample_rate,
             double nominal_frequency,
             double kp,
             double ki)
{
    if (pll == NULL)
        return 0;

    if (!validate_config(sample_rate,
                         nominal_frequency,
                         kp,
                         ki))
        return 0;

    pll->sample_rate = sample_rate;
    pll->nominal_frequency = nominal_frequency;
    pll->proportional_gain = kp;
    pll->integral_gain = ki;

    pll->phase = 0.0;
    pll->integrator = 0.0;
    pll->estimated_frequency = nominal_frequency;

    return 1;
}

/* Process one input phase sample */
double pll_step(PLLState *pll, double input_phase)
{
    double phase_error;
    double dt;

    if (pll == NULL)
        return 0.0;

    dt = 1.0 / pll->sample_rate;

    /* Phase detector */
    phase_error = wrap_phase(input_phase - pll->phase);

    /* PI loop filter */
    pll->integrator +=
        pll->integral_gain * phase_error * dt;

    /* Limit integrator correction */
    if (pll->integrator > pll->sample_rate / 2.0)
        pll->integrator = pll->sample_rate / 2.0;

    if (pll->integrator < -pll->sample_rate / 2.0)
        pll->integrator = -pll->sample_rate / 2.0;

    /* Frequency estimation */
    pll->estimated_frequency =
        pll->nominal_frequency +
        pll->integrator +
        pll->proportional_gain * phase_error;

    /* NCO phase update */
    pll->phase = wrap_phase(
        pll->phase +
        TWO_PI * pll->estimated_frequency * dt
    );

    return phase_error;
}
