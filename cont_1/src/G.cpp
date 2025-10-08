#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>
#include <climits>
#include <cmath>


int main()
{
    size_t flute_price;
    size_t n;

    std::cin >> flute_price >> n;
    std::vector<size_t> coins(n);

    size_t total_sum = 0;

    for (size_t i = 0; i < n; ++i)
    {
        std::cin >> coins[i];
        total_sum += 2 * coins[i];
    }

    size_t min_cnt = size_t(-1);
    bool is_resolve = false;

    size_t max_mask = (size_t)powl(3, n);
    

    for (size_t mask = 0; mask < max_mask; mask++)
    {
        size_t sum = 0;
        size_t cnt = 0;
        size_t mask_cpy = mask;

        for (size_t coin_num = 0; coin_num < n; coin_num++)
        {
            size_t choice = mask_cpy % 3;

            sum += choice * coins[coin_num];
            cnt += choice;
            mask_cpy /= 3;
        }

        if (sum == flute_price)
        {
            is_resolve = true;
            min_cnt = std::min(min_cnt, cnt);
        }
    }

    if (is_resolve)
        std::cout << min_cnt << "\n";

    else if (total_sum >= flute_price)
        std::cout << "Change\n";

    else
        std::cout << "Impossible\n";

    return 0;
}
