#include<iostream>
#include<memory>

using namespace std;

class IEngine {
public:
    virtual void start () = 0;
    virtual ~IEngine() =  default;
};

class PetrolEngine : public IEngine {
public:
    void start() override {
        cout << "Running on petrol engine" << endl;
    }
};

class ElectricEngine : public IEngine {
public:
    void start() override {
        cout << "Running on electric engine" << endl;
    }
};

class Car {
private:
    unique_ptr<IEngine> engine;
public:
    Car(unique_ptr<IEngine> eng) {
        engine = move(eng);
    }
    void setEngine(unique_ptr<IEngine> eng) {
        engine = move(eng);
    }
    void drive() {
        engine->start();
    }
};
int main () {
    Car c1(make_unique<PetrolEngine>());
    c1.drive();
    c1.setEngine(make_unique<ElectricEngine>());
    c1.drive();
    shared_ptr<IEngine> s1 = make_shared<PetrolEngine>();
    cout << "Initial Count: " << s1.use_count() << endl;
    {
        shared_ptr<IEngine> s2 = s1;
        cout << "Inside block count: " <<s1.use_count() <<endl;
    }
    cout << "After block ends: " <<s1.use_count() << endl;
    return 0;
}