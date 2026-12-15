#include <iostream>
#include<string>
using namespace std;

class IEngine {
public:
    virtual void start() = 0;
    virtual ~IEngine() = default;
};

class PetrolEngine : public IEngine {
public:
    void start() override {
        cout << "Running on petrol Engine" <<endl;
    }
};
class ElectricEngine : public IEngine {
public:
     void start() override {
        cout << "Running on electric Engine"<<endl;
    }
};
class Car {
private:
    IEngine* engine;
public:
    Car(IEngine* eng) {
        engine = eng;
    } 
    void setEngine (IEngine* eng) {
        engine = eng;
    }
    void drive () {
        engine->start();
        cout << "Car is driving" << endl;
    }
};
int main () {
    PetrolEngine pe1;
    ElectricEngine ee1;
    Car c1(&pe1);
    c1.drive();
    c1.setEngine(&ee1);
    c1.drive();
    return 0;
}