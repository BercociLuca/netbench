#include <iostream>
#include <vector>
#include <optional>
#include "netbench/stats.h"

int main(){
    std::vector<double> test;

    auto avr=average(test);

    if(avr.has_value())
        std::cout<<*avr<<std::endl;
    else
        std::cout<<"Test vector empty"<<std::endl;

    return 0;
}