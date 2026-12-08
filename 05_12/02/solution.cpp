#include <iostream>
#include <fstream>
#include <numeric>
#include <stdlib.h>
#include <string>
#include <math.h>
#include <set>
#include <functional>
#include <vector>
#include <algorithm>


int append(int display_num, int pressed_val){
    return display_num * 10 + pressed_val;
}

int multiply(int display_num, int pressed_val){
    return display_num * pressed_val;
}

int divide(int display_num, int pressed_val){
    return display_num / pressed_val;
}

int change_num(int display_num, int from, int to){
    char buff[256];
    int ret = 0;
    _itoa_s(display_num, buff, 256, 10);
    char* c = buff;
    while(*c != '\0'){
        if((*c - '0') == from)
            *c = to + '0';
        c++;
    }
    return atoi(buff);
}

int to_oct(int display_num){
    char buff[256];
    _itoa_s(display_num, buff, 256, 8);
    return std::stoi(buff);
}

int backspace(int display_num){
    return display_num / 10;
}

void calc_number(int input, int depth, std::vector<std::function<int(int)>>& functions, std::set<int>& numbers){
    for(auto func : functions){
        int ret = func(input);
        if(ret > 9999){
            continue;
        }
        auto inserted = numbers.insert(ret).second;
        if(!inserted)
            continue;

        calc_number(ret, depth + 1, functions, numbers);
    }
}

int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }

    std::string keys;
    if(!std::getline (input_file, keys)){
        std::cout << "Something's broken" << std::endl;
        return -1;
    }

    std::set<int> numbers;
    std::vector<std::function<int(int)>> functions;
    int offset = 0;
    size_t idx;

    while((idx = keys.find(' ', offset)) != std::string::npos){
        std::string button = keys.substr(offset, idx - offset);
        button = button.substr(1, button.size() - 2);
        if(button[0] == '/'){
            auto func = std::bind(divide,std::placeholders::_1, button[1] - '0');
            functions.push_back(func);
        }
        else if(button[0] == '*'){
            auto func = std::bind(multiply,std::placeholders::_1, button[1] - '0');
            functions.push_back(func);
        }
        else if(button == "oct"){
            auto func = std::bind(to_oct, std::placeholders::_1);
            functions.push_back(func);
        }
        else if(button == "bksp"){
            auto func = std::bind(backspace, std::placeholders::_1);
            functions.push_back(func);
        }
        else if(button[0] >= '0' && button[0] <= '9'){
            if(button.size() == 1){
                auto func = std::bind(append, std::placeholders::_1, button[0] - '0');
                functions.push_back(func);
            }
            else{
                int from = button[0] - '0';
                int to = button[3] - '0';
                auto func = std::bind(change_num, std::placeholders::_1, from, to);
                functions.push_back(func);
            }
        }
        offset = idx + 1;
    }
    calc_number(0, 0, functions, numbers);
    int sum = 0;
    std::cout << std::accumulate(numbers.begin(), numbers.end(), 0ll) << std::endl;


    return 0;
}