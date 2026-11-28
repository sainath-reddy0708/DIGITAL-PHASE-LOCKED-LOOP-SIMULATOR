#include "project.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void)
{
    PLLState pll;

    double error;

    /* Test phase wrapping */
    assert(fabs(wrap_phase(0.0)) < 1e-9);

    assert(fabs(wrap_phase(2.0 * PI)) < 1e-9);

    assert(fabs(wrap_phase(3.0 * PI) + PI) < 1e-9);

    printf("Test 1: Phase wrapping passed.\n");

    /* Test valid initialization */
    assert(pll_init(&pll, 1000.0, 50.0,
                    20.0, 5.0) == 1);

    printf("Test 2: PLL initialization passed.\n");

    /* Test invalid configuration */
    assert(pll_init(&pll, 1000.0, 600.0,
                    20.0, 5.0) == 0);

    printf("Test 3: Invalid configuration passed.\n");

    /* Test PLL tracking with matching input */
    assert(pll_init(&pll, 1000.0, 50.0,
                    20.0, 5.0) == 1);

    for (int i = 0; i < 100; i++)
    {
        double input_phase =
            wrap_phase(TWO_PI * 50.0 * i / 1000.0);

        error = pll_step(&pll, input_phase);
    }

    assert(fabs(pll.estimated_frequency - 50.0) < 1e-6);

    printf("Test 4: Frequency tracking passed.\n");

    /* Test phase error */
    assert(fabs(error) < 1e-6);

    printf("Test 5: Phase error calculation passed.\n");

    printf("\nAll tests passed successfully!\n");

    return 0;
}
