#include<iostream>
#include<memory>
#include<string>
using namespace std;

class IDatabase {
public:
    virtual void save(const string& s) = 0;
    virtual ~IDatabase() = default;
};

class MYSQLDatabase : public IDatabase {
public:
    void save(const string& s) override {
        cout << "Saved: " << s <<" to MYSQL database" << endl;
    }
};

class MongoDBDatabase : public IDatabase {
public:
    void save(const string& s) override {
        cout << "saved: " << s << " to MongoDB database" << endl;
    }
};

class OrderService {
private:
    unique_ptr<IDatabase> db;
public:
    OrderService(unique_ptr<IDatabase> database) {
        db = move(database);
    }
    void setDatabase(unique_ptr<IDatabase> database) {
        db = move(database);
    }
    void placeOrder(const string& order) {
        cout << "Processing order: " << order << endl;
        db->save(order);
    }
};

int main () {
    OrderService service(make_unique<MYSQLDatabase>());
    service.placeOrder("laptop");
    service.setDatabase(make_unique<MongoDBDatabase>());
    service.placeOrder("headphone");
    return 0;
}