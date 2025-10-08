#include <iostream>
#include <stack>

constexpr size_t BRAKET_TYPES_CNT = 4;

struct Bracket
{
    const char open ;
    const char close;
};

constexpr Bracket Brackets[BRAKET_TYPES_CNT] = {
    {'{', '}'},
    {'[', ']'},
    {'(', ')'},
    {'<', '>'}
};

int main() {

    std::string str;

    std::cin >> str;

    std::stack<char> stack;
    
    for (const char& ch : str)
    {
        for (size_t i = 0; i < BRAKET_TYPES_CNT; i++)
        {
            if (ch == Brackets[i].open)
            {
                stack.push(Brackets[i].close);
                break;
            }
            
            else if (ch == Brackets[i].close)
            {
                if (!stack.empty() && stack.top() == Brackets[i].close)
                {
                    stack.pop();
                    break;
                }
                
                else
                {
                    std::cout << "NO\n";
                    return 0;
                }
            }
        }
    }

    std::cout << (stack.empty() ? "YES" : "NO") << std::endl ;

    return 0;
}