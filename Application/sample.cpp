#include <iostream>
#include <memory>
#include <string>

using namespace std;

class Sample {};

void foo1(void) {
    Sample *sp = new Sample;
    delete sp;
}

void foo2(void) {
    unique_ptr<Sample> sp = make_unique<Sample>();
}

int main() {
    return 0;
}
