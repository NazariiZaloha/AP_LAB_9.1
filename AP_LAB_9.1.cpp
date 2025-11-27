#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

//
// ===== term_ns =====
//

namespace term_ns {
    double g_x = 0.0;

    void set_x(double x) {
        g_x = x;
    }

    double first_term() {
        return g_x; // term_0 = x
    }

    double next_term(double term_n, int n) {
        // term_{n+1} = term_n * x^2 * (2n+1)/(2n+3)
        double numerator = (2.0 * n + 1.0);
        double denominator = (2.0 * n + 3.0);
        double ratio = (g_x * g_x) * (numerator / denominator);
        return term_n * ratio;
    }
}

//
// ===== series_ns =====
//

namespace series_ns {
    double g_eps = 1e-6;
    double g_x = 0.0;

    void set_globals(double x, double eps) {
        g_x = x;
        g_eps = eps;
        term_ns::set_x(x);
    }

    double compute_series_sum(int& terms_used) {
        terms_used = 0;

        if (std::abs(g_x) >= 1.0)
            return NAN;

        double sum = 0.0;
        double term = term_ns::first_term();
        int n = 0;

        while (std::abs(term) >= g_eps) {
            sum += term;
            ++terms_used;
            ++n;

            term = term_ns::next_term(term, n - 1);

            if (n > 1000000) break;
        }

        return 2.0 * sum;
    }
}

//
// ===== main =====
//

int main() {
    std::cout << " f(x) = ln((1+x)/(1-x)) = 2 * (x + x^3/3 + x^5/5 + ...)\n";

    double x_start, x_end, dx, eps;
    std::cout << " x_start x_end dx eps:\n";

    if (!(std::cin >> x_start >> x_end >> dx >> eps)) {
        std::cerr << "Помилка вводу.\n";
        return 1;
    }
    if (dx == 0.0) {
        std::cerr << "dx не може бути 0.\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(8);

    std::cout << "\n+-----------------------------------------------------------------------+\n";
    std::cout << "|   x\t\t| f(x)\t\t| S(x)\t\t| k terms |\n";
    std::cout << "+-----------------------------------------------------------------------+\n";

    bool forward = (dx > 0.0);

    for (double x = x_start;
         forward ? (x <= x_end + 1e-12) : (x >= x_end - 1e-12);
         x += dx) 
    {
        series_ns::set_globals(x, eps);
        int terms_used = 0;
        double series_sum = series_ns::compute_series_sum(terms_used);

        double fx;
        if (std::abs(x) < 1.0) {
            fx = std::log((1.0 + x) / (1.0 - x));
        }
        else {
            fx = std::numeric_limits<double>::quiet_NaN();
        }

        std::cout << "| " << std::setw(12) << x << " | "
                  << std::setw(18) << fx << " | "
                  << std::setw(18) << series_sum << " | "
                  << std::setw(10) << terms_used << " |\n";

        if (forward && x > 1e6) break;
        if (!forward && x < -1e6) break;
    }

    std::cout << "+-----------------------------------------------------------------------+\n";
    return 0;
}
