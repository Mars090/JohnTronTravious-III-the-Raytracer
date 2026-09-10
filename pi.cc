#include "constants.h"
#include <iomanip>
#include <iostream>

// Monte Carlo estimation of pi: sample points in [-1,1]^2 and take the
// fraction landing inside the unit circle, scaled by 4 (area of the square).
int main()
{
    std::cout << std::fixed << std::setprecision(12);

    int inside_circle = 0;
    int inside_circle_stratified = 0;

    int sqrt_N = 1000;

    for (int i = 0; i < sqrt_N; i++)
    {
        for (int j = 0; j < sqrt_N; j++)
        {
            auto x = random_double(-1, 1);
            auto y = random_double(-1, 1);

            if (x * x + y * y < 1)
                inside_circle++;

            // Stratified sampling: one random sample per grid cell, which
            // reduces variance versus pure random sampling.
            x = 2 * ((i + random_double()) / sqrt_N) - 1;
            y = 2 * ((j + random_double()) / sqrt_N) - 1;

            if (x * x + y * y < 1)
                inside_circle_stratified++;
        }
    }

    std::cout
        << "Regular    Estimate of Pi = "
        << (4.0 * inside_circle) / (sqrt_N * sqrt_N) << '\n'
        << "Stratified Estimate of Pi = "
        << (4.0 * inside_circle_stratified) / (sqrt_N * sqrt_N) << '\n';
}
