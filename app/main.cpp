#include <iostream>
#include <stdexcept>
#include <vector>
#include <string_view>
#include "calculator.h"
int main(){

    std::string input {};
    std::cout<< "Start of  session. Enter what you want to calculate:"<<std::endl;
    while(true) {
        if(!std::getline(std::cin, input) || input =="q" || input == "exit") {
            std::cout<<"exiting..." ;break;
        }

        if(input.find_first_not_of(" \t")==std::string::npos){continue;}

        std::cout<<"= ";

        try {
            std::cout << run_process(input)<<std::endl;;
        }
        catch (const ParseError &e) {
            std::cerr << "ERROR:" << e.what()<<std::endl;
            std::cout<<std::string(e.pos(), ' ')+ '^'<<std::endl;

        }
        catch (const std::exception &e) {
            std::cerr << "ERROR:" << e.what()<<std::endl;
        }

        }

    return 0;
}