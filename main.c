#include "project.h"

int main(int argc, char *argv[])
{
    FILE *fp;

    PLLState pll;

    double sample_rate;
    double nominal_frequency;
    double kp;
    double ki;

    double input_phase;
    double phase_error;

    int sample_count;

    const char *filename =
        (argc > 1) ? argv[1] : "data/sample_input.txt";

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    if (fscanf(fp, "%lf %lf %lf %lf",
               &sample_rate,
               &nominal_frequency,
               &kp,
               &ki) != 4)
    {
        printf("Error: Invalid configuration.\n");
        fclose(fp);
        return 1;
    }

    if (!pll_init(&pll, sample_rate,
                  nominal_frequency, kp, ki))
    {
        printf("Error: Invalid PLL parameters.\n");
        fclose(fp);
        return 1;
    }

    if (fscanf(fp, "%d", &sample_count) != 1 ||
        sample_count <= 0 ||
        sample_count > 1000000)
    {
        printf("Error: Invalid sample count.\n");
        fclose(fp);
        return 1;
    }

    printf("\nDIGITAL PLL SIMULATOR\n");
    printf("-----------------------------------------------\n");

    printf("%-8s %-15s %-15s %-15s\n",
           "Sample", "Input Phase",
           "PLL Phase", "Frequency");

    printf("-----------------------------------------------\n");

    for (int i = 0; i < sample_count; i++)
    {
        if (fscanf(fp, "%lf", &input_phase) != 1)
        {
            printf("Error: Missing input sample %d.\n", i + 1);
            fclose(fp);
            return 1;
        }

        if (!isfinite(input_phase))
        {
            printf("Error: Invalid phase sample.\n");
            fclose(fp);
            return 1;
        }

        phase_error = pll_step(&pll, input_phase);

        printf("%-8d %-15.6f %-15.6f %-15.6f\n",
               i + 1,
               input_phase,
               pll.phase,
               pll.estimated_frequency);
    }

    printf("-----------------------------------------------\n");
    printf("Final Estimated Frequency: %.6f Hz\n",
           pll.estimated_frequency);

    fclose(fp);

    return 0;
}
