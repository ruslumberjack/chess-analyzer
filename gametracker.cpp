#include "DoubleLinked.h"
#include <fstream>
#include <iostream>
#include <string>

int main(){
    int turn_count{0}; //initialize turn count to 0
    MyDoubleLinkedList chess_turns; //object
    
    //open file with error message if something goes wrong.
    std::string filename;
    std::cout << "Enter a game to review: ";
    std::cin >> filename;
    std::cout << "\n";

    std::ifstream data_file;
    data_file.open(filename);

    if(!data_file){
        std::cout << "ERROR: " << filename << " could not be opened...\n";
        exit(1);
    }

    //process file. 
    std::string player_1;
    std::string player_2;
        //while the data file has something to read, keep reading
    while(data_file /*&& player_1[player_1.size() - 1] != '#'*/){
        //for every two plays update the turn count by 1.
        turn_count++;
        data_file >> player_1;
        //first play goes to player 1 string. if the last character is '#', then ONLY push back that play to the node and break the while loop. game ends after checkmate.
        if(player_1[player_1.size() - 1] == '#'){
            chess_turns.push_back(true, player_1, turn_count);
            break;
        }
        //otherwise, get the player 2 string from the file. 
        else{
            data_file >> player_2;
            //if the last character is # for plaeyer 2, push back both and break the while loop. 
            if(player_2[player_2.size() - 1] == '#'){
                chess_turns.push_back(true , player_1, turn_count);  //white
                chess_turns.push_back(false , player_2, turn_count); //black
                break;
            }
            //if everything is ok just push back both of them. continue with while loop.
            chess_turns.push_back(true , player_1, turn_count);  //white
            chess_turns.push_back(false , player_2, turn_count); //black
        }
    }

    chess_turns.set_m_temporary_location(chess_turns.get_head_location()); //setting the temporary pointer to the head after creation of every node.
    chess_turns.print_first_move(); //print the first move. 
    char decision;
    while(chess_turns.get_quit_program() == false){ //while quit program variable if false keep asking user for input 
        std::cout << "Enter n/p/q: ";
        std::cin >> decision;
        chess_turns.traverse(decision); //traverse node based off of input
    }
    //after we quit just end the review and delete every node.
    std::cout << "--- Ending Review ---\n";
    data_file.close(); 
    //close file
}



