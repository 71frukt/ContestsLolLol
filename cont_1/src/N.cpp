#include <iostream>

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t n;
    std::cin >> n;
    
    if (n == 0) {
        std::cout << 0 << std::endl;
        return 0;
    }
    
    long long first;
    std::cin >> first;
    
    long long current_best = first;
    long long global_best  = first;
    
    for (size_t i = 1; i < n; i++)
    {
        long long cur;
        std::cin >> cur;

        current_best = std::max(cur, current_best + cur);
        global_best = std::max(global_best, current_best);
    }
    
    std::cout << global_best << std::endl;
    
    return 0;
}