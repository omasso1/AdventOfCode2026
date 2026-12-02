#include <iostream>
#include <fstream>
#include <string>

int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }


    std::string instructions;
    std::getline (input_file, instructions);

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
    std::cout << sum << std::endl;


    return 0;
}