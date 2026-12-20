#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>
using namespace std;

class a {
private:
    double x;
    double y;
    double z;
    double b;

public:
    a(double x, double y, double z, double b)
        : x(x), y(y), z(z), b(b) {}

    double calculate() {
        if (!isfinite(b)) {
            return numeric_limits<double>::quiet_NaN();
        }

        double denom = 1.0 + x / 1.0 + (y * y) / 2.0 + (z * z * z) / 6.0;
        if (fabs(denom) < 1e-12) {
            return numeric_limits<double>::quiet_NaN();
        }

        double num = sqrt(pow(fabs(x * x - z), 0.3)) - cbrt(fabs(y + 2.0 * b));
        return num / denom;
    }
};

class b {
private:
    double x;
    double y;
    double z;

public:
    b(double x, double y, double z)
        : x(x), y(y), z(z) {}

    double calculate() {
        if (fabs(y + z) < 1e-12) {
            return numeric_limits<double>::quiet_NaN();
        }

        // У формулі є 3/x; в x == 0 беремо малий зсув, щоб не було nan
        double effX = (fabs(x) < 1e-12) ? 1e-9 : x;

        double sinTerm = sin(pow(y + z, 3.0));
        double denom = (3.0 / effX) + (sinTerm * sinTerm);
        if (fabs(denom) < 1e-12) {
            return numeric_limits<double>::quiet_NaN();
        }

        double num = y + atan(pow(fabs(effX * effX + z), 0.1));
        double expPart = y * exp(-((effX + z) / (y + z)));
        return effX * (num / denom + expPart);
    }
};

int main() {
    cout << "1:" << endl;
    double x = 0.48 * 10;
    double y = 0.47 * 10;
    double z = -1.32 * 10;

    b oB(x, y, z);
    double valueB = oB.calculate();

    a oA(x, y, z, valueB);
    double valueA = oA.calculate();

    cout << "b = " << valueB << endl;
    cout << "a = " << valueA << endl;
    cout << endl;

    cout << "2:" << endl;
    for (int step = -10; step <= 10; step += 2) {
        x = step * 0.1;

        b oB(x, y, z);
        double valueB = oB.calculate();

        a oA(x, y, z, valueB);
        double valueA = oA.calculate();

        int aPrec = (step == 0) ? 12 : 6;

        cout << left
            << "x = " << fixed << setprecision(2) << setw(8) << x
            << "b = " << fixed << setprecision(6) << setw(16) << valueB
            << "a = " << fixed << setprecision(aPrec) << setw(20) << valueA
            << endl;
    }

    return 0;
}