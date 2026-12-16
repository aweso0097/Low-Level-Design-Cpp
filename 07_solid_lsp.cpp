#include<iostream>
using namespace std;
class Bird {
public:
    virtual void eat() = 0;
    virtual ~Bird() = default;
};
class FlyingBird : public Bird {
public:
    virtual void fly() = 0;
};

class Sparrow : public FlyingBird {
public:
    void eat() override {
        cout << "Sparrow is eating" << endl;
    } 
    void fly () override {
        cout << "Sparrow is flying" << endl;
    }
};
class Penguine : public Bird {
public:
    void eat() override {
        cout << "Penguine is eating.." << endl;
    }
    void swim () {
        cout << "Penguine can swim" << endl;
    }
};
void feedBird(Bird& b) {
    b.eat();
}
void makeBirdFly(FlyingBird& b) {
    b.fly();
}
int main () {
    Sparrow s1;
    Penguine p1;
    feedBird(s1);
    feedBird(p1);
    makeBirdFly(s1);
    return 0;
}