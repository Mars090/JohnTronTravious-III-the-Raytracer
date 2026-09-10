#include "constants.h"
#include "vec3.h"

#include <iomanip>
#include <iostream>

// Monte Carlo estimate, over uniformly sampled sphere directions, of the
// expected value of cos^2(theta) between direction d and the z-axis.
double f(const vec3 &d)
{
    auto cosine_squared = d.z() * d.z();
    return cosine_squared;
}

// Uniform sampling over a sphere: every direction has probability 1/(4*pi).
double pdf(const vec3 &d)
{
    return 1 / (4 * pi);
}

int main()
{
    int N = 1000000;
    auto sum = 0.0;

    for (int i = 0; i < N; i++)
    {
        vec3 d = random_unit_vector();
        auto f_d = f(d);
        sum += f_d / pdf(d);
    }

    std::cout << std::fixed << std::setprecision(12);
    std::cout << "I = " << sum / N << '\n';
}
