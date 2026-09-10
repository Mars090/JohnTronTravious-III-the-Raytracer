#include "constants.h"

#include <cmath>
#include <iostream>

// Prints 200 direction vectors sampled uniformly over the unit sphere,
// using r1 for the azimuthal angle and r2 for height (z = 1 - 2*r2), with
// sqrt(r2*(1-r2)) giving the correct radial weighting for uniform coverage.
int main()
{
    for (int i = 0; i < 200; i++)
    {
        auto r1 = random_double();
        auto r2 = random_double();

        auto x = std::cos(2 * pi * r1) * 2 * std::sqrt(r2 * (1 - r2));
        auto y = std::sin(2 * pi * r1) * 2 * std::sqrt(r2 * (1 - r2));
        auto z = 1 - 2 * r2;

        std::cout << x << " " << y << " " << z << '\n';
    }
}
