#include "help.hpp"


std::string Help::trim(const std::string &str)
{

    std::string whitespace = " \t\n\r";
    size_t start = str.find_first_not_of(whitespace);
    
    
    if (start == std::string::npos)
        return "";
    
    size_t end = str.find_last_not_of(whitespace);
    
    return str.substr(start, end - start + 1);
}

std::vector<std::string> Help::split_command(std::string commads)
{
    std::vector<std::string> args ;
    std::istringstream iss(commads);
    std::string tokens;

    while(iss >> tokens)
    {
        
        if (tokens[0] == ':')
        {
            size_t  pos  = commads.find(tokens);
            
            std::string cur = commads.substr(pos);
            args.push_back(Help::clear_stirng(cur));
            break;
        }
        else
        {
            args.push_back(Help::clear_stirng(tokens));
        }
    }
    return args;

}

std::string Help::nick_name(std::string nick)
{
    return (nick.empty() ? "*" : nick); 

}

std::string Help::clear_stirng(std::string str)
{
    std::string temp = "";
    for (size_t i = 0; i < str.length(); i++)
    {
        if (std::isprint(str[i]) || str[i] == '\001' )
            temp += str[i];
    }
    return temp;
}

std::string Help::removetowpoints(std::string str)
{
    if (!str.empty() && str[0] == ':')
        return str.substr(1);
    return str;
}

int Help::find_towpoints(std::vector<std::string> commandss)
{

    for (size_t i = 0; i < commandss.size(); i++)
    {
        if (!commandss[i].empty() && commandss[i][0] == ':')
        {
            if (commandss[i].length() == 1 )
            {
                return -1;
            }

            return i;
        }
    }
    return -1;
}

std::vector<std::string> Help::split_target(std::string target )
{
    std::vector<std::string> cur;
    size_t end = target.find(',');
    size_t start = 0;
    while (end != std::string::npos)
    {
        cur.push_back(target.substr(start, end - start));
        start = end + 1;
        end = target.find(',', start);
    }

    cur.push_back(target.substr(start));
    return cur;
}

int Help::getRandomNumber(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

