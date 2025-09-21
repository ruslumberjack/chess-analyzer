#include <iostream>
#include <string>

struct Node{
    Node *next;
    Node *prev;
    
    bool white{true}; //data for if its white or not
    std::string location; //just location string
    int m_turn; //turn of specific move
};

class MyDoubleLinkedList{
    private:
        Node *m_head{nullptr};
        Node *m_tail{nullptr};
        Node *m_temporary_location{nullptr}; //temporary location that we use to get around
        bool quit_program{false}; //condition to quit program
        int m_count{0};

    public:
        void display_turn();
        void push_back(bool white_input, std::string location_input, int turn_count);
        void set_quit_program(bool condition){quit_program = condition;};
        bool get_quit_program(){return quit_program;};
        void set_m_temporary_location(Node *head){m_temporary_location = head;};
        Node *get_head_location(){return m_head;};
        void pop();
        bool empty();
        void traverse(char letter);
        void print_first_move();

        ~MyDoubleLinkedList(){
            while(!empty()){
                pop();
            }
        }

};