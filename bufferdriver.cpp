// Driver to test the buffer class.
// This driver demonstrates the different methods of the buffer class
// by using a while loop menu.

#include "buffer.cpp"

int main() {
    // instantiate buffer class obect
    Buffer buffer1;

    // acquire filename from user
    std::cout << "Please input a filename: ";
    buffer1.getFileName();

    // generate table from file acquired from user
    buffer1.createTable();

    // store conditional parameter for while loop
    char resp;

    // while loop allows user to see multiple methods offered by class
    while( !(resp == 'q') && !(resp == 'Q')){
        std::cout << "------------------------------------------------------------------" << std::endl;
        std::cout << "Please choose from the following options:" << std::endl;
        std::cout << "Show All States:   (A)" << std::endl;
        std::cout << "Show Single State: (B)" << std::endl;
        std::cout << "Quit:              (Q)" << std:: endl;
        std::cin >> resp;
        std::cout << "------------------------------------------------------------------" << std::endl;
        switch(resp){
            case 'A':
            case 'a': 
                // entire table (all state information) is output.
                buffer1.outputTable();
                break;
            case 'b':
            case 'B': {
                // user can decide which specific state to output 
                std::cout << "Input state: ";
                std::string state;
                std::cin >> state;
                // user passes their desired state to putput
                buffer1.outputState(state);
                break;
            }
            case 'q':
            case 'Q':
                std::cout << "Goodbye" << std::endl;
                break;
            default:
                std::cout << "Invalid input." << std::endl;
                break;
        }
    }
}
