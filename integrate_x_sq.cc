#include "constants.h"

#include <cmath>
#include <iomanip>
#include <iostream>

// Inverse CDF mapping a uniform d in [0,1) to x following a cubic distribution.
double icd(double d)
{
    return 8.0 * std::pow(d, 1.0 / 3.0);
}

// PDF matching icd(), used to unbias the importance-sampled estimate.
double pdf(double x)
{
    return (3.0 / 8.0) * x * x;
}

int main()
{
    int N = 1;
    auto sum = 0.0;

    for (int i = 0; i < N; i++)
    {
        auto z = random_double();
        if (z == 0.0)
            continue; // Avoid a domain error at icd(0).

        auto x = icd(z);
        sum += x * x / pdf(x);
    }

    std::cout << std::fixed << std::setprecision(12);
    std::cout << "I = " << (sum / N) << '\n';
}
