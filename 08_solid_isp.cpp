#include<iostream>
#include<string>
using namespace std;
class IPrinter {
public:
    virtual void print() = 0;
    virtual ~IPrinter()  = default;
};
class IScanner {
public:
    virtual void scan() = 0;
    virtual ~IScanner() = default;
};
class IFax {
public:
    virtual void fax() = 0;
    virtual ~IFax() = default;
};

class SimplePrinter : public IPrinter {
public:
    void print() override {
        cout << "Simple printer is printing" << endl;
    }
};

class AllInOnePrinter : public IPrinter,public IFax,public IScanner {
public:
    void print() override {
        cout << "All in one printer is printing.." << endl;
    }
    void fax() override {
        cout << "All in one printer is faxing.." << endl;
    }
    void scan() override {
        cout << "All in one printer is scanning.." << endl;
    }
};
void runPrintJob(IPrinter& p) {
    p.print();
}
void runScanJob(IScanner& s) {
    s.scan();
}

int main() {
    SimplePrinter s;
    AllInOnePrinter a;
    runPrintJob(s);
    runPrintJob(a);
    runScanJob(a);
    a.fax();
    return 0;
}
