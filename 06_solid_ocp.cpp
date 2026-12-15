#include<iostream>
#include<string>
using namespace std;

class IDiscount {
public:
    virtual double calculate(double amount) const = 0;
    virtual ~IDiscount() = default;
};

class RegularDiscount :  public IDiscount{
public:
    double calculate(double amount) const override {
        return amount*0.05;
    }
};

class VIPDiscount : public IDiscount {
public:
    double calculate(double amount) const override {
        return amount * 0.2;
    }
};

class StudentDiscount : public IDiscount {
public:
    double calculate(double amount) const override {
        return amount * 0.1;
    }
};

class PriceCalculator {
public:
    double getFinalPrice(double amount,const IDiscount& discount) {
        return amount - discount.calculate(amount);
    }
};

int main () {
    RegularDiscount r1;
    StudentDiscount s1;
    VIPDiscount v1;
    PriceCalculator p;
    cout << "Regular final price: " << p.getFinalPrice(1000, r1) << endl;
    cout << "Student final price: " << p.getFinalPrice(1000, s1) << endl;
    cout << "VIP final price: "     << p.getFinalPrice(1000, v1) << endl;
    return 0;
}