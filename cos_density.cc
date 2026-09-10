#include "constants.h"
#include <iomanip>
#include <iostream>
#include "vec3.h"

// Function integrated over the hemisphere: cos^3(theta), where theta is the
// angle between direction d and the surface normal (z-axis).
double f(const vec3 &d)
{
    auto cos_theta = d.z();
    return cos_theta * cos_theta * cos_theta;
}

// PDF for cosine-weighted hemisphere sampling: cos(theta) / pi.
double pdf(const vec3 &d)
{
    return d.z() / pi;
}

// Monte Carlo estimate of f(d)/pdf(d) using cosine-weighted sampling,
// demonstrating variance reduction from matching the PDF to the integrand.
int main()
{
    int N = 1000000;

    auto sum = 0.0;

    for (int i = 0; i < N; i++)
    {
        vec3 d = random_cosine_direction();
        sum += f(d) / pdf(d);
    }

    std::cout << std::fixed << std::setprecision(12);

    std::cout << "PI/2 = " << pi / 2.0 << '\n';

    std::cout << "Estimate = " << sum / N << '\n';
}
