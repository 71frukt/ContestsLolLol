#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t n;
    std::cin >> n;
    
    std::vector<int> a(n);
    std::vector<int> b(n);

    for (size_t i = 0; i < n; i++) std::cin >> a[i];
    for (size_t i = 0; i < n; i++) std::cin >> b[i];
    
    struct suitable
    {
        size_t index;
        int    val;
    };

    std::vector<suitable> prefix_max_a(n);
    prefix_max_a[0] = {0, a[0]};

    for (size_t i = 1; i < n; i++)
    {
        if (a[i] > prefix_max_a[i-1].val)
        {
            prefix_max_a[i].val   = a[i];
            prefix_max_a[i].index = i;
        }
        
        else
        {
            prefix_max_a[i].val   = prefix_max_a[i - 1].val;
            prefix_max_a[i].index = prefix_max_a[i - 1].index;
        }
    }

    int max_sum = std::numeric_limits<int>::min();

    size_t a_i = 0;
    size_t b_j = 0;

    for (size_t j = 0; j < n; j++)
    {
        int current_sum = prefix_max_a[j].val + b[j];
        
        if (current_sum > max_sum)
        {
            max_sum = current_sum;
            a_i = prefix_max_a[j].index;
            b_j = j;
        }
    }

    std::cout << a_i << " " << b_j << std::endl;

    return 0;
}