#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Notification {
public:
    virtual void send(const string& msg) {
        cout << "Generic notification: " << msg << endl;
    }

    virtual ~Notification() = default;
};

class EmailNotification : public Notification {
public:
    void send(const string& msg) override {
        cout << "Email notification: " << msg << endl;
    }
};

class SMSNotification : public Notification {
public:
    void send(const string& msg) override {
        cout << "SMS notification: " << msg << endl;
    }
};

int main() {
    EmailNotification email;
    SMSNotification sms;

    vector<Notification*> notifications;
    notifications.push_back(&email);
    notifications.push_back(&sms);

    for (Notification* n : notifications) {
        n->send("Order shipped!");
    }

    return 0;
}