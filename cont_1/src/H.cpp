#include <cassert>
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <string>
#include <climits>
#include <cmath>

const std::string ONELINE_COMM_START  = "//";
const std::string ONELINE_COMM_END    = "\n";

const std::string MANYLINE_COMM_START = "/*";
const std::string MANYLINE_COMM_END   = "*/";

const std::string CODE_STR_START      = "\"";
const std::string CODE_STR_END        = "\"";

const std::string CODE_CHAR_START     = "\'";
const std::string CODE_CHAR_END       = "\'";


enum Condition
{
    PARSING_CODE,

    PARSING_ONLINE_COMM,
    PARSING_MANYLINES_COMM,
    PARSING_CODE_STR,
    PARSING_CODE_CHAR
};

void ParceCodeHandle        (const std::string& input, size_t& index, std::string& res);
void OnelineCommentHandle   (const std::string& input, size_t& index, std::string& res);
void ManylinesCommentHandle (const std::string& input, size_t& index, std::string& res);
void CodeStrHandle          (const std::string& input, size_t& index, std::string& res);
void CodeCharHandle         (const std::string& input, size_t& index, std::string& res);
void DecideHowToParce       (const std::string& input, size_t& index, std::string& res, Condition cur_cond);

void DeleteComments(const std::string& input, std::string& res)
{
    if (input.size() == 0)
        res = "";
    
    size_t index = 0;

    ParceCodeHandle(input, index, res);
}

void DecideHowToParce(const std::string& input, size_t& index, std::string& res, Condition cur_cond)
{
    if (index == input.size())
        return;
    
    switch (cur_cond) {
    
    case PARSING_CODE:
    {
        if (input.compare(index, ONELINE_COMM_START.length(), ONELINE_COMM_START) == 0)
        {
            index += ONELINE_COMM_START.length();
            OnelineCommentHandle(input, index, res);
        }
        
        else if (input.compare(index, MANYLINE_COMM_START.length(), MANYLINE_COMM_START) == 0)
        {
            index += MANYLINE_COMM_START.length();
            ManylinesCommentHandle(input, index, res);
        }

        else if (input.compare(index, CODE_STR_START.length(), CODE_STR_START) == 0)
        {
            res += CODE_STR_START;
            index += CODE_STR_START.length();
            CodeStrHandle(input, index, res);
        }

        else if (input.compare(index, CODE_CHAR_START.length(), CODE_CHAR_START) == 0)
        {
            res += CODE_CHAR_START;
            index += CODE_CHAR_START.length();
            CodeCharHandle(input, index, res);
        }
        
        else
            res.push_back(input[index++]);

        break;
    }

    case PARSING_MANYLINES_COMM:
    {
        index++;
        break;
    }

    case PARSING_ONLINE_COMM:
    {
        index++;
        break;
    }

    case PARSING_CODE_STR:
    {
        res.push_back(input[index]);
        index++;
        break;
    }

    case PARSING_CODE_CHAR:
    {
        res.push_back(input[index]);
        index++;
        break;
    }

    }


}

void ParceCodeHandle(const std::string& input, size_t& index, std::string& res)
{
    while (index < input.size())
    {
        DecideHowToParce(input, index, res, PARSING_CODE);
    }
}

void OnelineCommentHandle(const std::string& input, size_t& index, std::string& res)
{
    while (input.compare(index, ONELINE_COMM_END.length(), ONELINE_COMM_END) != 0 
       && index < input.size())
    {
        DecideHowToParce(input, index, res, PARSING_ONLINE_COMM);
    }

    res.push_back('\n');
    index += ONELINE_COMM_END.length();
}

void ManylinesCommentHandle(const std::string& input, size_t& index, std::string& res)
{
    while (input.compare(index, MANYLINE_COMM_END.length(), MANYLINE_COMM_END) != 0 
       && index < input.size())
    {
        DecideHowToParce(input, index, res, PARSING_MANYLINES_COMM);
    }
    
    res.push_back(' ');
    index += MANYLINE_COMM_END.length();
}

void CodeStrHandle(const std::string& input, size_t& index, std::string& res)
{
    while (input.compare(index, CODE_STR_END.length(), CODE_STR_END) != 0 
       && index < input.size())
    {
        DecideHowToParce(input, index, res, PARSING_CODE_STR);
    }

    res   += CODE_STR_END;
    index += CODE_STR_END.length();
}

void CodeCharHandle(const std::string& input, size_t& index, std::string& res)
{
    while (input.compare(index, CODE_CHAR_END.length(), CODE_CHAR_END) != 0 
       && index < input.size())
    {
        DecideHowToParce(input, index, res, PARSING_CODE_CHAR);
    }


    res   += CODE_CHAR_END;
    index += CODE_CHAR_END.length();
}

int main()
{
    std::string res;

    std::string input;
    std::string line;
    while (std::getline(std::cin, line)) {
        input += line + "\n";
    }

    DeleteComments(input, res);

    std::cout << res;
}
