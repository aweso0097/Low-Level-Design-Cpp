#include<iostream>
#include<memory>
using namespace std;

class IBillingStrategy {
public:
    virtual double calculateBill(int hours) const = 0;
    virtual ~IBillingStrategy() = default;
};
class HourlyStrategy : public IBillingStrategy {
public:
    double calculateBill(int hours) const override {
        return hours*50.0;
    }
};
class WeeklyStrategy : public IBillingStrategy {
public:
    double calculateBill(int hours) const override {
        return 100;
    }
};
class VIPStrategy : public IBillingStrategy {
public:
    double calculateBill(int hours) const override {
        return 0.0;
    }
};
class BillingService {
private:
    unique_ptr<IBillingStrategy>strategy;
public:
    BillingService(unique_ptr<IBillingStrategy> strg) {
        strategy = move(strg);
    }
    void setStrategy(unique_ptr<IBillingStrategy> strg) {
        strategy = move(strg);
    }
    double generateBill(int hours) const {
        return strategy->calculateBill(hours);
    }
};
int main() {
    BillingService b1(make_unique<HourlyStrategy>());
    cout << "Hourly Bill (4 hrs): Rs. " << b1.generateBill(4) << endl;

    b1.setStrategy(make_unique<WeeklyStrategy>());
    cout << "Weekend Flat Bill (4 hrs): Rs. " << b1.generateBill(4) << endl;

    b1.setStrategy(make_unique<VIPStrategy>());
    cout << "VIP Bill (4 hrs): Rs. " << b1.generateBill(4) << endl;

    return 0;
}