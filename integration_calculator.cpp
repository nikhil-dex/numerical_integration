#include "integration_calculator.h"
#include <cmath>

namespace {
    constexpr double EPSILON = 1e-8;
}

// Function definitions
double f1(double x) { return sin(x); }
double f2(double x) { return 1.0 / (1.0 + pow(x, 2)); }
double f3(double x) { return x / (1 + pow(x, 2)); }
double f4(double x) { return pow(x, 2); }
double f5(double x) { return exp(x); }
double f6(double x) { return cos(x); }
double f7(double x) { return tanh(x); }
double f8(double x) { return sinh(x); }
double f9(double x) { return cosh(x); }
double f10(double x) { return x * x * x; }
double f11(double x) { return sqrt(1.0 + x * x); }
double f12(double x) { return log(1.0 + x * x); }
double f13(double x) { return atan(x); }
double f14(double x) { return 1.0 / sqrt(1.0 + x * x); }
double f15(double x) { return exp(-x * x); }
double f16(double x) { return fabs(x); }
double f17(double x) { return (fabs(x) < EPSILON) ? 1.0 : sin(x) / x; }
double f18(double x) { return 1.0 / (1.0 + exp(-x)); }
double f19(double x) { return x * sin(x); }
double f20(double x) { return exp(-fabs(x)); }

std::string getFunctionName(int choice) {
    switch(choice) {
        case 1: return "sin(x)";
        case 2: return "1/(1+x²)";
        case 3: return "x/(1+x²)";
        case 4: return "x²";
        case 5: return "e^x";
        case 6: return "cos(x)";
        case 7: return "tanh(x)";
        case 8: return "sinh(x)";
        case 9: return "cosh(x)";
        case 10: return "x³";
        case 11: return "sqrt(1+x²)";
        case 12: return "ln(1+x²)";
        case 13: return "arctan(x)";
        case 14: return "1/sqrt(1+x²)";
        case 15: return "e^{-x²}";
        case 16: return "|x|";
        case 17: return "sin(x)/x";
        case 18: return "1/(1+e^{-x})";
        case 19: return "x·sin(x)";
        case 20: return "e^{-|x|}";
        default: return "Unknown";
    }
}

// Trapezoidal Method
IntegrationResult TrapezoidalFormula(std::function<double(double)> f, double a, double b, int n) {
    IntegrationResult result;
    result.success = true;
    result.errorMessage = "";
    
    if (n <= 0) {
        result.success = false;
        result.errorMessage = "Number of intervals must be greater than 0";
        return result;
    }
    
    double h = (b - a) / n;
    result.h = h;
    
    std::vector<double> arrayX;
    std::vector<double> arrayY;
    
    for (int i = 0; i <= n; ++i) {
        arrayX.push_back(a + (i * h));
    }
    
    for (double num : arrayX) {
        arrayY.push_back(f(num));
    }
    
    result.xValues = arrayX;
    result.yValues = arrayY;
    
    double sum = 0;
    for (int i = 1; i < static_cast<int>(arrayY.size()) - 1; i++) {
        sum += arrayY[i];
    }
    
    result.result = (h / 2.0) * (arrayY.front() + arrayY.back() + 2.0 * sum);
    return result;
}

// Simpson's 1/3rd method
IntegrationResult SimpsonFormula1by3(std::function<double(double)> f, double a, double b, int n) {
    IntegrationResult result;
    result.success = true;
    result.errorMessage = "";
    
    if (fmod(n, 2) != 0) {
        result.success = false;
        result.errorMessage = "Error: n must be an even number for Simpson's 1/3rd rule";
        return result;
    }
    
    if (n <= 0) {
        result.success = false;
        result.errorMessage = "Number of intervals must be greater than 0";
        return result;
    }
    
    double h = (b - a) / n;
    result.h = h;
    
    std::vector<double> arrayX;
    std::vector<double> arrayY;
    
    for (int i = 0; i <= n; i++) {
        arrayX.push_back(a + (i * h));
    }
    
    for (double num : arrayX) {
        arrayY.push_back(f(num));
    }
    
    result.xValues = arrayX;
    result.yValues = arrayY;
    
    double sumOdd = 0, sumEven = 0;
    for (int i = 1; i < static_cast<int>(arrayY.size()) - 1; i++) {
        if (i % 2 == 0) {
            sumEven += arrayY[i];
        } else {
            sumOdd += arrayY[i];
        }
    }
    
    result.result = h / 3 * (arrayY.front() + arrayY.back() + 4 * sumOdd + 2 * sumEven);
    return result;
}

// Simpson's 3/8th method
IntegrationResult SimpsonFormula3by8(std::function<double(double)> f, double a, double b, int n) {
    IntegrationResult result;
    result.success = true;
    result.errorMessage = "";
    
    if (fmod(n, 3) != 0) {
        result.success = false;
        result.errorMessage = "Error: n must be a multiple of 3 for Simpson's 3/8th rule";
        return result;
    }
    
    if (n <= 0) {
        result.success = false;
        result.errorMessage = "Number of intervals must be greater than 0";
        return result;
    }
    
    double h = (b - a) / n;
    result.h = h;
    
    std::vector<double> arrayX;
    std::vector<double> arrayY;
    
    for (int i = 0; i <= n; i++) {
        arrayX.push_back(a + (i * h));
    }
    
    for (double num : arrayX) {
        arrayY.push_back(f(num));
    }
    
    result.xValues = arrayX;
    result.yValues = arrayY;
    
    double sumOf_3_multiple = 0, sumOf_remaining = 0;
    for (int i = 1; i <= static_cast<int>(arrayY.size()) - 1; i++) {
        if (fmod(i, 3) == 0) {
            sumOf_3_multiple += arrayY[i];
        } else {
            sumOf_remaining += arrayY[i];
        }
    }
    
    result.result = (3 * h / 8) * (arrayY.front() + arrayY.back() + 2 * sumOf_3_multiple + 3 * sumOf_remaining);
    return result;
}
