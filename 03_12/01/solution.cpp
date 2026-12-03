#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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
        std::vector<int> tree_positions;
        std::vector<bool>& row = trees[y];

        for(size_t x = 0; x < row.size(); x++){
            bool tree = row[x];
            if(tree)
                tree_positions.push_back(x);
        }

        for(int i = 0; i < tree_positions.size(); i++){
            int first_pos = tree_positions[i];

            for(int j = i+1; j < tree_positions.size(); j++){
                int second_pos = tree_positions[j];
                int rect_size = second_pos - first_pos;
                //check if rect can fit
                if(y + rect_size >= trees.size())
                    break;

                int down_rect_y = y + rect_size;
                if(trees[down_rect_y][first_pos] && trees[down_rect_y][second_pos])
                    count++;
            }
        }
    }

    std::cout << "number of trees: " << count << std::endl;


    return 0;
}