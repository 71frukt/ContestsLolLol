#include <iostream>

int main()
{    
    size_t N, k;
    std::cin >> N >> k;
    
    size_t res = 1;
    size_t cur = 1;
    
    while (cur != k)
    {
        if (cur * 10 <= N)
            cur *= 10;

        else
        {
            while (cur % 10 == 9 || cur >= N)
                cur /= 10;

            cur++;
        }

        res++;
    }
    
    std::cout << res << "\n";
    
    return 0;
}