#include <cstddef>
#include <iostream>

char GetChar(int n, size_t pos)
{
    if (n == 1)
        return 'a';
    
    size_t mid = (1LL << (n - 1));
    
    if (pos == 1)
        return 'a' + n - 1;

    else if (pos <= mid)
        return GetChar(n - 1, pos - 1);
    
    else
        return GetChar(n - 1, pos - mid);
}

int main()
{
    int N, K, L;
    std::cin >> N >> K >> L;
    
    for (long long i = K; i <= L; i++) {
        std::cout << GetChar(N, i);
    }
    std::cout << std::endl;
    
    return 0;
}
