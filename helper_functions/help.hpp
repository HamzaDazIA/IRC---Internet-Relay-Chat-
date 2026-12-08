#ifndef HELP_HPP
#define HELP_HPP

#include <iostream>
#include <vector>
#include <sstream>
#include <cstdlib>

class Help
{
    
    private:
        Help();
    public:
        static std::string trim(const std::string &str);
        static std::vector<std::string> split_command(std::string commads);
        static std::string nick_name(std::string nick);
        static std::string clear_stirng(std::string str);
        static std::string removetowpoints(std::string str);
        static int find_towpoints(std::vector<std::string> commandss);
        static std::vector<std::string> split_target(std::string target);
        static int getRandomNumber(int min, int max);
};

#endif
