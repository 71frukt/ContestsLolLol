#include <iostream>
#include <vector>


void GetGreyCode(size_t deep, std::vector<size_t>& code)
{
    if (deep == 0)
        return;

    if (deep == 1)
    {
        code.push_back(0);
        code.push_back(1);

        return;
    }

    // else

    GetGreyCode(deep - 1, code);

    size_t code_size = code.size();

    for (size_t i = 0; i < code_size; i++)
    {
        size_t el_indx = code_size - i - 1;

        code[el_indx] <<= 1;
        code.push_back(code[el_indx] + 1);
    }

    return;
}

int main()
{
    size_t N = 0;
    std::cin >> N;

    std::vector<size_t> arr;

    GetGreyCode(N, arr);

    for (const auto& elem : arr)
    {
        size_t mask = 1;

        for (size_t shift = 0; shift < N; shift++)
        {
            std::cout << !!(elem & mask);
            mask <<= 1;
        }

        std::cout << std::endl;
    }

    return 0;
}
