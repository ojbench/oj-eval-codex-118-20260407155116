#include "src.hpp"
#include <iostream>

int main(){
    fraction<long long> f1; // 0/1
    fraction<long long> f2 = 2; // 2/1
    fraction<long long> f3(2,-6); // -1/3
    std::cout << f1 << "\n" << f2 << "\n" << f3 << "\n";
    f1 = fraction<long long>() - (f3 ^ -1ll); // 0 - (-3)^-1 => -1/ -3 -> 1/3
    std::cout << f1 << "\n";
    f1 += f1; // 2/3
    std::cout << f1 << "\n";
    f1 *= f1; // 4/9
    std::cout << f1 << "\n";
    f1 ^= -1ll; // 9/4
    std::cout << f1 << "\n";
    f1 -= f1; // 0/1
    std::cout << f1 << "\n";
    std::cout << static_cast<double>(f1) << "\n"; // 0
    std::cout << (f1 ? 1 : 0) << "\n"; // 0
    fraction<long long> a=1,b=2;
    std::cout << int(a==b) << " " << int(a<b) << "\n"; // 0 1
    try{
        fraction<long long> z=0;
        auto x = z ^ -114514ll;
        (void)x;
    }catch(const std::exception &e){
        std::cout << e.what() << "\n";
    }
    return 0;
}
