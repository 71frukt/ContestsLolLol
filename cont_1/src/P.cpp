// #pragma GCC optimize("O3, loop-unroll")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <cstdlib>
#include <iostream>
#include <sys/types.h>
#include <vector>

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    size_t n, m;
    std::cin >> n >> m;
    
    std::vector<ssize_t> arr_v(n);

    for (size_t i = 0; i < n; i++)
    {
        std::cin >> arr_v[i];
    }
    
    for (size_t i = 0; i < m; i++)
    {
        ssize_t target_sum;
        std::cin >> target_sum;
        
        size_t window_left = 0;
        ssize_t cur_sum = 0;
        
        bool found = false;
        
        for (size_t window_right = 0; window_right < n; window_right++)
        {
            cur_sum += arr_v[window_right];
            
            while (cur_sum > target_sum && window_left <= window_right)
            {
                cur_sum -= arr_v[window_left];
                window_left++;
            }
            
            if (cur_sum == target_sum)
            {
                std::cout << (window_left + 1) << " " << (window_right + 2) << "\n";
                found = true;
                break;
            }
        }
        
        if (!found)
        {
            std::cout << "Not found\n";
        }
    }
    
    return 0;
}