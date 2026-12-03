#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

//hy --> horizontal yes
//vy --> vertical yes
bool hy(const std::vector<std::string>& grid, const std::string& word, int r, int c){
    if(c + (int)word.size() > (int)grid[r].size()){
        return false;
    }

    for(int k = 0; k < (int)word.size(); k++){
        if(grid[r][c +k] != word[k]){
            return false;
        }
    }
    return true;
}

bool vy(const std::vector<std::string>& grid, const std::string& word, int r, int c){
    if(r + (int)word.size() > (int)grid.size()){
        return false;
    }

    for(int k = 0; k < (int)word.size(); k++){
        if(grid[r + k][c] != word[k]){
            return false;
        }
    }
    return true;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    for(int r = 0; r < (int)grid.size(); r++){
        std::string row(grid[r].size(), '#');
        solution.push_back(row);
    }
    for(int w = 0; w < (int)words.size(); w++){
        std::string word = words[w];
        bool found = false;
        
        for(int r = 0; r < (int)grid.size() && !found; r++){
            for(int c = 0; c < (int)grid[r].size() && !found; c++){

                if(hy(grid, word, r, c)){
                    for(int k=0; k < (int)word.size(); k++){
                        solution[r][c+k] = word[k];
                    }
                    found = true;
                }
                else if(vy(grid, word, r, c)){
                    for(int k = 0; k< (int)word.size(); k++){
                        solution[r+k][c] = word[k];
                    }
                    found = true;
                }
            }
        }
        if(!found){
            not_found.push_back(word);
        }
    }
}


int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}