#include <iostream>
#include <vector>
#include <cmath>
#include <functional>
using namespace std;
namespace {
    constexpr double EPSILON = 1e-8;
}

// List of different Funtions
double f1(double x){
    return sin(x);
}
double f2(double x) {
    return 1.0 / (1.0 + pow(x,2));
}
double f3(double x){
    return x/(1+pow(x,2));
}
double f4(double x){
    return pow(x,2);
}
double f5(double x){
    return exp(x);
}
double f6(double x) { 
    return cos(x); 
}
double f7(double x) { 
    return tanh(x); }
double f8(double x) { 
    return sinh(x); 
}
double f9(double x) { 
    return cosh(x); 
}
double f10(double x) { 
    return x * x * x;
 }
double f11(double x) { 
    return sqrt(1.0 + x * x);
 }
double f12(double x) { 
    return log(1.0 + x * x); 
}
double f13(double x) { 
    return atan(x); 
}
double f14(double x) { 
    return 1.0 / sqrt(1.0 + x * x); 
}
double f15(double x) { 
    return exp(-x * x); 
}
double f16(double x) { 
    return fabs(x); 
}
double f17(double x) { 
    return (fabs(x) < EPSILON) ? 1.0 : sin(x) / x; 
}
double f18(double x) { 
    return 1.0 / (1.0 + exp(-x)); 
}
double f19(double x) { 
    return x * sin(x); 
}
double f20(double x) { 
    return exp(-fabs(x)); 
}


//Trapezoidal Method
double TrapezoidalFormula(function<double(double)>f){
    double a, b, h,sum;
    int n,i=0;
    vector<double>arrayY;
    vector<double> arrayX;

    cout<<"Enter the lower limit:"<<endl;
    cin >> a;
    cout<<"Enter the upper limit:"<<endl;
    cin >> b;
    cout << "\nEnter the number of intervals 'n':"<<endl;
    cin >> n;
  
    h = (b - a) / n;   

    for (int i = 0; i <= n; ++i) {
        arrayX.push_back(a + (i * h));
    }
    cout<<"range from "<<a<<" to "<<b<<", h = "<<h<<", and interval = "<<n<<" :"<<endl;

    for(double num: arrayX){
        arrayY.push_back(f(num));
        cout<<"X"<<i<<" = "<<num<<" | "<<"Y"<<i<<" = "<<arrayY[i]<<endl;
        i++;
    }
    for(int i=1;i<arrayY.size()-1;i++){
        sum+=arrayY[i];
    }
    cout<<"Trapezoidal Result::"<<endl;
    cout<< (h / 2.0) * (arrayY.front() + arrayY.back() + 2.0 * sum)<<endl;
    cout<<"-------------"<<endl;
    return 1;

}


//Simpson's 1/3rd method
double SimpsonFormula1by3(function<double(double)>f){
    double a,b,n,h;
    double sumOdd=0,sumEven=0;
    vector<double>arrayX;
    vector<double>arrayY;
    int i=0;

    cout<<"Enter the lower limit:"<<endl;
    cin>>a;
    cout<<"Enter the upper limit:"<<endl;
    cin>>b;
    cout<<"enter the even number of interval:"<<endl;
    cin>>n;

    if(fmod(n,2)!=0){
        cout<<"Error enter the even value of n for simpson 1/3rd rule:"<<endl;
        return 1;
    }
    h=(b-a)/n;
    
    for(int i=0;i<=n;i++){
        arrayX.push_back(a+(i*h));
    }
    cout<<"range from "<<a<<" to "<<b<<", h = "<<h<<", and interval = "<<n<<" :"<<endl;

    for(double num: arrayX){
        arrayY.push_back(f(num));
        cout<<"X"<<i<<" = "<<num<<" | "<<"Y"<<i<<" = "<<arrayY[i]<<endl;
        ++i;
        
    }
    for(int i=1;i<arrayY.size()-1;i++){
        if(i%2==0){
            sumEven+=arrayY[i];
        }else{
            sumOdd+=arrayY[i];
        }
    }
    cout<<"Simpson's 1/3rd Result::"<<endl;
    cout<< h/3*(arrayY.front()+arrayY.back()+4*sumOdd+2*sumEven)<<endl;
    cout<<"-----------"<<endl;
    return 1;
}


//Simpson's 3/8th method
double SimpsonFormula3by8(function<double(double)>f){
    double a,b,n,h;
    double sumOf_3_multiple = 0,sumOf_remaining = 0;
    vector<double>arrayX;
    vector<double>arrayY;
    int i=0;

    cout<<"Enter the lower limit:"<<endl;
    cin>>a;
    cout<<"Enter the upper limit:"<<endl;
    cin>>b;
    cout<<"Enter the interval in multiple of three:"<<endl;
    cin>>n;
     if(fmod(n,3)!=0){
        cout<<"Error enter the value of multiple of 3 of n for simpson 3/8th rule:"<<endl;
        return 1;
    }
    h=(b-a)/n;

    for(int i=0;i<=n;i++){
        arrayX.push_back(a+(i*h));
    }

    cout<<"range from "<<a<<" to "<<b<<", h = "<<h<<", and interval = "<<n<<" :"<<endl;
    for(double num: arrayX){
        arrayY.push_back(f(num));
        cout<<"X"<<i<<" = "<<num<<" | "<<"Y"<<i<<" = "<<arrayY[i]<<endl;
        i++;
    }

    for(int i = 1 ;i<=arrayY.size()-1;i++){
        if(fmod(i,3)==0){
            sumOf_3_multiple+=arrayY[i];
        }else{
            sumOf_remaining+=arrayY[i];
        }
    }
    cout<<"Simpson's 3/8th Result::"<<endl;
    cout<< (3*h/8)*(arrayY.front()+arrayY.back()+2*sumOf_3_multiple+3*sumOf_remaining)<<endl;
    cout<<"--------------"<<endl;
    return 1;
    
}

int main() {
    int method_choice,function_choice;
    
    while(true){

        cout<<"Choose the numerical integration method:"<<endl;
        cout<<"1. Trapezoidal Rule"<<endl;
        cout<<"2. Simpson's 1/3rd Rule"<<endl;  
        cout<<"3. Simpson's 3/8th Rule"<<endl;
        cout<<"0. to Exit::"<<endl;
        cout<<"Enter your choice :";
        cin>>method_choice;
        function<double(double)> f;

        switch(method_choice){
            case(0):
              return 0;
            default:
               break;
              
        }

        cout<<"Choose the function:"<<endl;
        cout<<"1. sin(x)"<<endl;
        cout<<"2. 1/(1+x^2)"<<endl;
        cout<<"3. x/(1+x^2)"<<endl;
        cout<<"4. x^2"<<endl;
        cout<<"5. e^x"<<endl;
        cout<<"0. to Exit::"<<endl;
        cout<<"Enter your choice :";
        cin>>function_choice;
    
        switch(function_choice){
            case 1:
               f = f1;
               break;
            case 2:
               f = f2;
               break;
            case 3:
               f = f3;
               break;
            case 4:
               f = f4;
               break;
            case 5:
               f = f5;
               break;
            case 0:
               return 0;
            default:
               cout<<"Invalid choice::";
               return 1;
        }

        switch(method_choice){
            case 1:
                TrapezoidalFormula(f);
                break;
            case 2:
                SimpsonFormula1by3(f);
                break;
            case 3:
                SimpsonFormula3by8(f);
                break;
            default:
                cout<<"Invalid choice::";
                return 1;
        }
    
     
    }
    return 0;
}

