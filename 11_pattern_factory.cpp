#include<iostream>
#include<string>
#include<memory>
using namespace std;

class INotification { 
public:
    virtual void send(const string& msg) const = 0;
    virtual ~INotification() = default;
};
class EmailNotification : public INotification {
public:
    void send(const string& msg) const override {
        cout << "Sent " << msg << " via Email" << endl;
    }
};
class SMSNotification : public INotification {
public:
    void send(const string& msg) const override {
        cout << "Sent " << msg << " via SMS" << endl;
    }
};
class PUSHNotification : public INotification {
public:
    void send(const string& msg) const override {
        cout << "Sent " << msg << " via app" << endl;
    }
};
class NotificationFactory {
public:
    static unique_ptr<INotification> create(const string& type) {
        if(type == "Email") return make_unique<EmailNotification>();
        if(type == "SMS")   return make_unique<SMSNotification>();
        if(type == "PUSH")  return make_unique<PUSHNotification>();
        else return nullptr;
    }
};

int main() {
    for (const string& type : {"Email", "PUSH", "FAX"}) {
        auto n = NotificationFactory::create(type);
        if (n != nullptr) {
            n->send("Order confirmed!");
        } else {
            cout << "Unknown type: " << type << endl;
        }
    }
    return 0;
}
