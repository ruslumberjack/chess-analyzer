#include "DoubleLinked.h"
#include <string>
#include <iostream>

void MyDoubleLinkedList::push_back(bool white_input, std::string location_input, int turn_count){
    //create new node with all data in it. call it item.
    Node *item = new Node;
    item -> next = nullptr;
    item -> white = white_input;
    item -> location = location_input;
    item -> m_turn = turn_count;
    //if its empty, make the previous nullptr for sure and point head and tail to the newly created item. exit.
    if(empty()){
        item->prev = nullptr;
        m_head = item;
        m_tail = item;
        return;
    }
    //if not empty, point the tail to the item and declare item as the new tail. set previous to point at the tail before we move it.
    m_tail -> next = item;
    item -> prev = m_tail;
    m_tail = item;
    

}
void MyDoubleLinkedList::pop(){
    //if its somehow empty just return and send error message.
    if(empty()){
        std::cout << "Something went wrong. Tried to pop when empty. \n";
        return;
    }
    //set current to the tail. If there's only one node (a.k.a head and tail are the same), set everything's next and prev to nullptr and delete :D
    Node *curr = m_tail;
    if(m_tail == m_head){
        curr->next = nullptr;
        curr->prev = nullptr;
        m_tail = nullptr;
        m_head = nullptr;
        delete curr;
    }
    //if not just move tail over to the one before it and delete the current. ez
    else{
        m_tail = curr->prev;
        delete curr;
    }
}

bool MyDoubleLinkedList::empty(){
    //if both tail and head pointing to nullptr then return true for empty. genius really
    if(m_tail == nullptr && m_head == nullptr){
        return true;
    }
    else{
        return false;
    }
}


void MyDoubleLinkedList::print_first_move(){
    //just printing first move. no if statements
    std::cout << "---Game Start---\n";
    std::cout << "Turn " << m_temporary_location -> m_turn << ": ";
    std::cout << "White - ";
    std::cout << m_temporary_location->location << "\n\n";
}

void MyDoubleLinkedList::traverse(char letter){
    //based off of user input. n, p, q.
    if(letter == 'n'){
        //if n, check if the next from our current location is nullptr. if it is, say no next move, say who won, etc.
        if(m_temporary_location->next == nullptr){
            std::cout << "No next move...\n";
            
            if(m_temporary_location->white == true){
                std::cout << "Game ended with White winning\n\n";
            }
            else{
                std::cout << "Game ended with Black winning\n\n";
            }
            
        }
        //if next is not empty, actually move over. output all the data.
        else{
            m_temporary_location = m_temporary_location->next;
            std::cout << "Turn " << m_temporary_location -> m_turn << ": ";
            if(m_temporary_location -> white == true){
                std::cout << "White - ";
            }
            else{
                std::cout << "Black - ";
            }

            std::cout << m_temporary_location->location << "\n\n";

        }
    }
    else if(letter == 'p'){
        //if its p, check if the previous location is empty. if it is, just say there's no previous move. dont move over.
        if(m_temporary_location->prev == nullptr){
            std::cout << "No previous move...\n\n";
            
        }
        //if the previous node is not empty, move over to the one before. output all the data. etc.
        else{
            m_temporary_location = m_temporary_location->prev;
            std::cout << "Turn " << m_temporary_location -> m_turn << ": ";
            if(m_temporary_location -> white == true){
                std::cout << "White - ";
            }
            else{
                std::cout << "Black - ";
            }

            std::cout << m_temporary_location->location << "\n\n";

        }
    }
    else if(letter == 'q'){
        //finally, if its q, set the private data member "quit_program" to true so that main will quit the while loop.
        quit_program = true;
        return;
    }

    

    

    else{
        //if user somehow inputted wrong letter just throw error message.
        std::cout << "No option for this letter.\n\n";
    }
}

