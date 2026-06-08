// Run and test your PercolationStats here
#include<iostream>
#include<random>
#include<stdlib.h>
#include<ctime>
#include"Percolation.hpp"
#include"PercolationStat.hpp"
#include"stopwatch.hpp"
using namespace std;

int main(){
    srand(time(0));

PercolationStats::test();

    return 0;
}