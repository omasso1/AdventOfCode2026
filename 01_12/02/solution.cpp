#include <algorithm>
#include <limits>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>

int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }

    std::vector<int> input_numbers;
    std::string number_str;
    while (std::getline (input_file, number_str)) {
        int number = std::stoi(number_str);
        input_numbers.push_back(number);
    }
    std::sort(input_numbers.begin(), input_numbers.end());

    int min_count_1 = std::numeric_limits<int>().max();
    int min_number_1 = -1;
    int min_count_2 = std::numeric_limits<int>().max();
    int min_number_2 = -1;
    int min_count_3 = std::numeric_limits<int>().max();
    int min_number_3 = -1;

    int current_number = input_numbers[0];
    int current_number_count = 1;
    for(int i=1; i<input_numbers.size(); i++){
        if(current_number == input_numbers[i]){
            current_number_count++;
        }
        else{
            if(current_number_count < min_count_1){
                min_count_3 = min_count_2;
                min_number_3 = min_number_2;
                min_count_2 = min_count_1;
                min_number_2 = min_number_1;
                min_count_1 = current_number_count;
                min_number_1 = current_number;
            }
            else if(current_number_count < min_count_2){
                min_count_3 = min_count_2;
                min_number_3 = min_number_2;
                min_count_2 = current_number_count;
                min_number_2 = current_number;
            }
            else if(current_number_count < min_count_3){
                min_count_3 = current_number_count;
                min_number_3 = current_number;
            }
            current_number = input_numbers[i];
            current_number_count = 1;
        }
    }

    if(current_number_count < min_count_1){
        min_count_3 = min_count_2;
        min_number_3 = min_number_2;
        min_count_2 = min_count_1;
        min_number_2 = min_number_1;
        min_count_1 = current_number_count;
        min_number_1 = current_number;
    }
    else if(current_number_count < min_count_2){
        min_count_3 = min_count_2;
        min_number_3 = min_number_2;
        min_count_2 = current_number_count;
        min_number_2 = current_number;
    }
    else if(current_number_count < min_count_3){
        min_count_3 = current_number_count;
        min_number_3 = current_number;
    }

    std::cout << min_number_1 << " " << min_count_1 << std::endl;
    std::cout << min_number_2 << " " << min_count_2 << std::endl;
    std::cout << min_number_3 << " " << min_count_3 << std::endl;
    std::cout << min_number_1 * min_number_2 * min_number_3;
    input_file.close();
    return 0;
}