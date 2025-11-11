#ifndef INTEGRATION_CALCULATOR_H
#define INTEGRATION_CALCULATOR_H

#include <functional>
#include <vector>
#include <string>

// Function definitions
double f1(double x);   // sin(x)
double f2(double x);   // 1/(1+x^2)
double f3(double x);   // x/(1+x^2)
double f4(double x);   // x^2
double f5(double x);   // e^x
double f6(double x);   // cos(x)
double f7(double x);   // tanh(x)
double f8(double x);   // sinh(x)
double f9(double x);   // cosh(x)
double f10(double x);  // x^3
double f11(double x);  // sqrt(1+x^2)
double f12(double x);  // ln(1+x^2)
double f13(double x);  // arctan(x)
double f14(double x);  // 1/sqrt(1+x^2)
double f15(double x);  // e^(-x^2)
double f16(double x);  // |x|
double f17(double x);  // sin(x)/x
double f18(double x);  // 1/(1+e^{-x})
double f19(double x);  // x*sin(x)
double f20(double x);  // e^{-|x|}

// Integration result structure
struct IntegrationResult {
    double result;
    std::vector<double> xValues;
    std::vector<double> yValues;
    double h;
    std::string errorMessage;
    bool success;
};

// Integration methods
IntegrationResult TrapezoidalFormula(std::function<double(double)> f, double a, double b, int n);
IntegrationResult SimpsonFormula1by3(std::function<double(double)> f, double a, double b, int n);
IntegrationResult SimpsonFormula3by8(std::function<double(double)> f, double a, double b, int n);

std::string getFunctionName(int choice);

#endif // INTEGRATION_CALCULATOR_H
