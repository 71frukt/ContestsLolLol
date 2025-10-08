#include <iostream>
#include <string>
#include <vector>
#include <map>


void BackTrack(const std::vector<std::pair<char, size_t>>& freq, int index, std::string& current, std::vector<std::string>& result)
{
    if (index == (int)freq.size())
    {
        result.push_back(current);
        return;
    }
    
    char ch       = freq[index].first;
    int max_count = freq[index].second;
    
    size_t original_size = current.size();
    
    for (int count = 0; count <= max_count; count++)
    {
        current.append(count, ch);
        BackTrack(freq, index + 1, current, result);
        current.resize(original_size);
    }
}

std::vector<std::string> GenSubsets(const std::string& s)
{
    std::map<char, int> freq_map;
        
    for (char c : s)
        freq_map[c]++;
    
    std::vector<std::pair<char, size_t>> freq(freq_map.begin(), freq_map.end());
    
    std::vector<std::string> result;
    std::string current;
    BackTrack(freq, 0, current, result);
    return result;
}

int main()
{
    std::string input;
    std::cin >> input;
    
    std::vector<std::string> subsets = GenSubsets(input);
    
    // std::cout << std::endl;

    for (const std::string& subset : subsets)
        std::cout << subset << std::endl;
    
    return 0;
}