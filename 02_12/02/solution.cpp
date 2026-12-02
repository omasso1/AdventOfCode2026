#include <iostream>
#include <fstream>
#include <string>

int calculate_length(const std::string& instructions){
    int sum = 0;
    int current_waypoint = 0;
    for(const auto& c : instructions){
        int dest = 0;
        switch(c){
            case 'r':
                dest = 0;
                break;
            case 'o':
                dest = 1;
                break;
            case 'y':
                dest = 2;
                break;
            case 'g':
                dest = 3;
                break;
            case 'b':
                dest = 4;
                break;
            case 'v':
                dest = 5;
                break;
            default:
                return -1;
        }
        int dist = (dest + 6 - current_waypoint - 1) % 6 + 1;
        sum += dist;
        current_waypoint = dest;
    }
    return sum;
}

int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }


    std::string instructions;
    std::getline (input_file, instructions);
    int sums[6] = {0};
    const char* letters = "rvbgyo\0";
    for(const auto& c : instructions){
        switch(c){
            case 'r':
                sums[0]++;
                break;
            case 'o':
                sums[5]++;
                break;
            case 'y':
                sums[4]++;
                break;
            case 'g':
                sums[3]++;
                break;
            case 'b':
                sums[2]++;
                break;
            case 'v':
                sums[1]++;
                break;
            default:
                return -1;
        }
    }

    std::string output;
    for(size_t letter_index=0; letter_index<sizeof(sums) / sizeof(int); letter_index++){
        for(int i=0; i < sums[letter_index]; i++){
            output += letters[letter_index];
        }
    }
    std::cout << calculate_length(output);


    return 0;
}