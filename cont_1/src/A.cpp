#include <iostream>
#include <sys/types.h>

int main()
{
    size_t N = 0;
    std::cin >> N;

    ssize_t res_num  = 0;
    ssize_t counter5 = 0;

    for (size_t i = 0; i < N; ++i) 
    {
        ssize_t input = 0;
        std::cin >> input;

        if (input == 5)
            counter5++;

        else
        {
            ssize_t need5 = (input / 5 - 1);

            if (counter5 < need5)
            {
                res_num += need5 - counter5;
                counter5 = 0;
            }
            else
                counter5 -= need5;
        }
    }

    std::cout << std::max(0l, res_num) << std::endl;
}
