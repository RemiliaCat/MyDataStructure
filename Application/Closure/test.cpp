#include <stdio.h>

auto make_counter(int step) {
    int value = 0;
    return [value, step]() mutable {
        int result = value;
        value += step;
        return result;
    };
}

int main() {
    auto next1 = make_counter(5);
    auto next2 = make_counter(10);
    for (int i = 0; i < 5; i++) {
        printf("%d\n", next1());
    }
}
