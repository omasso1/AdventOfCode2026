#include <ios>
#include <iostream>
#include <fstream>
#include <string>
#include <math.h>


bool test_solution(const std::string& solution, const std::string& barcode){
    for(int i=0; i<barcode.length(); i++){
        if(barcode[i] == '?')
            continue;

        if(solution[i % solution.length()] != barcode[i])
            return false;
    }

    return true;
};


int solve_min_barcode(const std::string& barcode){
    bool found = false;
    int min_length = 0;
    for(int possible_length = 1; possible_length <= barcode.length() && !found; possible_length++){
        std::string pattern(possible_length, '?');
        bool works = true;
        for(int w = 0; w <= ceil((float)barcode.length() / possible_length); w++){
            for(int i = 0; i < possible_length && works; i++){
                int idx = w * possible_length + i;
                if(idx >= barcode.length())
                    break;
                if(barcode[idx] == '?')
                    continue;

                if(pattern[i] == '?')
                    pattern[i] = barcode[idx];
                else if(pattern[i] != barcode[idx])
                    works = false;
            }
        }
        if(works){
                bool ret = test_solution(pattern, barcode);
                min_length = possible_length;
                std::cout << "solution to: " << barcode << ": "<<pattern << std::endl;
                found = true;
        }
    }
    return min_length;
}



int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }

    std::string barcode;
    int sum = 0;
    int lines = 0;
    while(std::getline (input_file, barcode)){
        lines++;
        int num = solve_min_barcode(barcode);
        if(num == 0){
            num = 1;
        }
        sum += num;
    }

    std::cout << "lines: " << lines << std::endl;
    std::cout << sum << std::endl;


    return 0;
}