#include <iostream>
#include <vector>

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    size_t n, q;
    std::cin >> n >> q;
    
    std::vector<ssize_t> arr(n);
    for (size_t i = 0; i < n; i++)
    {
        std::cin >> arr[i];
    }
    
    std::vector<ssize_t> diff_arr(n + 1, 0);
    
    for (size_t i = 0; i < q; i++)
    {
        size_t l, r;
        ssize_t x;
        std::cin >> l >> r >> x;
        
        diff_arr[l] += x;

        if (r + 1 < n)
        {
            diff_arr[r + 1] -= x;
        }
    }
    
    ssize_t current_add = 0;

    for (size_t i = 0; i < n; i++)
    {
        current_add += diff_arr[i];
        arr[i] += current_add;
    }
    
    for (size_t i = 0; i < n; i++) {
        std::cout << arr[i];
        if (i < n - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    
    return 0;
}