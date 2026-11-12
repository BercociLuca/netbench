#include <iostream>
#include <vector>
#include <optional>
#include "netbench/stats.h"

int main(){
    std::vector<double> test={0.54, 2.34, 3.12};

    auto avr=average(test);

    if(avr.has_value())
        std::cout<<*avr<<std::endl;
    else
        std::cout<<"Test vector empty"<<std::endl;

    return 0;
}