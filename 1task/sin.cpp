#include <iostream>
#include <vector>
#include <cmath>

#ifdef DATA_TYPE
    #if DATA_TYPE == 1
        using T = float;
    #else
        using T = double;
    #endif
#else   
    using T = double;
#endif

int main() {
    
    std::vector<T> nums;
    T x, sum = 0;
    int n = 10000000;

    for (int i = 0; i <= n-1; i++) {
        x = std::sin((2 * M_PI * i) / n);
        nums.push_back(x);
        sum += x;
    }
    std::cout << sum << std::endl;
}