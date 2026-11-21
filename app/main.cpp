#include <iostream>
#include <stdexcept>
#include <vector>
#include <string_view>
#include "calculator.h"

int main(){

    std::string input {" 2+2"};
    try{

        std::cout<<run_process(input);
    }
    catch(const std::exception& e){
        std::cerr<<"ERROR:"<< e.what();
        return 1;

    }


    return 0;
}