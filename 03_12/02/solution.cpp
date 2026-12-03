#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <intrin.h>

struct point{
    int x;
    int y;
};

int main(){
    std::ifstream input_file("./solution_input.txt");
    if(!input_file.good()){
        std::cout << "Couldn't open file" << std::endl;
        return -1;
    }


    std::string row_string;
    std::vector<std::vector<bool>> trees;
    int row_idx = 0;
    while(std::getline (input_file, row_string)){
        trees.push_back(std::vector<bool>());
        for(const auto& c : row_string){
            if(c == '#')
                trees[row_idx].push_back(true);
            else
                trees[row_idx].push_back(false);
        }
        row_idx++;
    }

    int count = 0;
    for(int y = 0; y < trees.size(); y++){
        for(int x = 0; x < trees[y].size(); x++){
            point top_left = {x,y};
            if(!trees[top_left.y][top_left.x])
                continue;

            std::vector<point> top_right;
            for(int sec_y = y; sec_y < trees.size(); sec_y++){
                for(int sec_x = x + 1; sec_x < trees[y].size(); sec_x++){
                    if(trees[sec_y][sec_x])
                        top_right.push_back(point{sec_x, sec_y});
                }
            }

            for(const point& p : top_right){
                point diff = {p.x - top_left.x, p.y - top_left.y};
                point bot_left = {top_left.x - diff.y, top_left.y + diff.x};
                point bot_right = {p.x - diff.y, p.y + diff.x};

                if(bot_left.x < 0 || bot_right.y >= trees.size())
                    continue;

                if(trees[bot_left.y][bot_left.x] && trees[bot_right.y][bot_right.x])
                    count++;    
            }
        }
    }

    std::cout << "number of trees: " << count << std::endl;


    return 0;
}