#ifndef PERCOLATIONSTAT_HPP
#define PERCOLATIONSTAT_HPP
#include<iostream>
#include<cmath>
#include"Percolation.hpp"
#include"stopwatch.hpp"
using namespace std;
class PercolationStats {
    double* openno;
    int N ;
    int T;
public:
    // perform independent trials on an n-by-n grid
    PercolationStats(int n, int trials){
        if(n<=0||trials<=0)throw invalid_argument("out of range");
        T=trials;
        N=n;
        openno = new double[trials];
        for(int i = 0; i<trials; i++){
            Percolation p(n);
            while(!p.percolates())p.open(rand()%n,rand()%n);
            openno[i]=double(p.numberOfOpenSites())/(n*n);
        }
    }


    // sample mean of percolation threshold
    double mean(){
        double sum=0;
        for(int i = 0; i<T; i++){
            sum = sum+ openno[i];
        }
        return sum/T;
    }

    // sample standard deviation of percolation threshold
    double stddev(){
        double sum=0;
        double x = mean();
        for(int i = 0; i<T; i++){
            sum = sum+ (openno[i]-x)*(openno[i]-x);
        }
        return sqrt(sum/(T-1));
    }

    // low endpoint of 95% confidence interval
    double confidenceLow(){
        return mean()-((1.96*stddev())/sqrt(T));
    }

    // high endpoint of 95% confidence interval
    double confidenceHigh(){
         return mean()+((1.96*stddev())/sqrt(T));
    }

    // test client
    static void test(){
        int n,t;
        cout<<"Enter no of trials : ";
        cin>>t;
        cout<<"Enter grid size : ";
        cin>>n;
        Stopwatch timer;
        PercolationStats ps(n,t);
        cout<<"Stats for "<<t<<" trials on an "<<n<<" by "<<n<<" grid :\n";
        cout<<"Mean : "<<ps.mean()<<endl;
        cout<<"Standard Deviation : "<<ps.stddev()<<endl;
        cout<<"Confidence low : "<<ps.confidenceLow()<<endl;
        cout<<"Confidence high : "<<ps.confidenceHigh()<<endl;
        cout<<"Elapsed time : "<<timer.elapsedTime()<<endl;
    }
    ~PercolationStats() {
    delete[] openno;
    openno =NULL;
}
};
#endif