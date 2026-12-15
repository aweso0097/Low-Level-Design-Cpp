#include <iostream>
#include <string>
#include <vector>
using namespace std;

class IPaymentMethod {
public:
    virtual void pay(double amount) = 0;
    virtual ~IPaymentMethod() = default;
};

class UPIPayment :public IPaymentMethod {
public:
    void pay(double amount) override {
        cout << amount << " Paid via UPI successsfully" << endl;
    }
};

class CreditCardPayment :public IPaymentMethod {
public:
    void pay(double amount) override {
        cout << amount << " Paid via Credit Card successfully" << endl;
    }
};
 void checkout(IPaymentMethod& method,double amount) {
        method.pay(amount);
    }
int main () {
    
    UPIPayment upi;
    CreditCardPayment cc;

   checkout(upi,200);
   checkout(cc,1200);

   return 0;
}