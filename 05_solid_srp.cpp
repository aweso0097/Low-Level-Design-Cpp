#include<iostream>
#include<string>
#include<cmath>
using namespace std;

class Invoice {
private:
    string item;
    int quantity;
    double pricePerUnit;
public:
    Invoice(const string& item, const int q,
        const double ppu) : item(item), quantity(q), pricePerUnit(ppu) {};

    string getItem() const{
        return item;
    }
    int getQuantity() const {
        return quantity;
    }
    double getTotal() const {
        return (double)quantity * pricePerUnit;
    }
};

class invoicePrinter {
public:
    void print(const Invoice& inv) {
        cout << "Item: " << inv.getItem() << endl;
        cout << "Quantity: "<< inv.getQuantity() << endl;
        cout << "Total: " << inv.getTotal() << endl;
    }
};

class invoiceRepository {
public:
    void save(const Invoice& inv) {
        cout << "Saving invoice for " << inv.getItem() << " in database" <<endl;
    }
};

int main () {
    Invoice i1("Mouse",12,129.8);
    invoicePrinter ip;
    invoiceRepository is;
    ip.print(i1);
    is.save(i1);
    return 0;
}