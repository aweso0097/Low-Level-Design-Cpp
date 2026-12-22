#include<iostream>
using namespace std;

class Logger {
private:
    int logCount = 0;
    Logger () {
        cout << "logger initialised" << endl;
    }
public:
    Logger(const Logger&) = delete;
    Logger& operator = (const Logger&) = delete;

    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    void log(const string& msg) {
        logCount++;
        cout << "Log#" << logCount << " "<< msg << endl;
    }
};
int main () {
    Logger& l1 = Logger::getInstance();
    Logger& l2 = Logger::getInstance();
    l1.log("message1");
    l2.log("message2");
    return 0;
}