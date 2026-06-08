#ifndef PERCOLATION_HPP
#define PERCOLATION_HPP
#include<iostream>
#include<stdexcept>
#include <iomanip>
using namespace std;
class Percolation {
    int* arr;
    int* size;
    int N;
    int count =0;
public:
    // creates n-by-n grid, with all sites initially blocked
    Percolation(int n){
        if(n<=0){throw invalid_argument("N out of range");
             return;}
             N=n;
         arr = new int[(n*n)+2]; 
         size = new int[(n*n)+2]; 
            for(int i =0; i< n*n ; i++){
                arr[i]= -1;
                size[i]=0;
            }
            arr[n*n]=N*N;
            arr[n*n + 1]=N*N+1;
            size[n*n]=1;
            size[n*n + 1]=1;
            
    } 
    int find(int p){
        if(p<0||p>N*N + 1){throw invalid_argument("p out of range");}
        while(p!=arr[p])p=arr[p];
        return p;
    }
    void unite(int p,int q){
        int rootp =find(p);
        int rootq =find(q);
        if(rootp==rootq)return;
        if(size[rootp]>size[rootq]){arr[rootq]=rootp; size[rootp] +=size[rootq];}
        else {arr[rootp]=rootq; size[rootq] +=size[rootp];}
    }
    bool connected(int q, int p){
        return find(p)==find(q);
    }
    // opens the site (row, col) if it is not open already
    void open(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return;}
        int i = row*N + col;
        if(arr[i]!=-1)return;
        count++;
        arr[i] =i; size[i]++;
        if(row==0)unite(i,N*N);
        if(row==N-1)unite(i,N*N + 1);
        if(row>0&&arr[i-N]!=-1)unite(i,i-N);
        if(row<N-1&&arr[i+N]!=-1)unite(i,i+N);
        if(col>0&&arr[i-1]!=-1)unite(i,i-1);
        if (col<N-1&&arr[i+1]!=-1)unite(i,i+1);
    }
    // is the site (row, col) open?
    bool isOpen(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return false;}
        return arr[row*N + col] !=-1;
    }
    
    // is the site (row, col) full?
    bool isFull(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return false;}
         if(arr[row*N + col] == -1) return false;  
        return connected(row*N + col, N*N); 
    }
    
    // returns the number of open sites
    int numberOfOpenSites(){
 return count;
    }
    
    // does the system percolate?
    bool percolates(){
        return connected(N*N,N*N +1);
    }
        void print(){
        for(int i =0; i< N ; i++){
            for(int j =0; j< N ; j++){
                cout<<setw(3)<<arr[i*N + j]<<"  ";
            }
            cout<<endl;
        }
    }
    // unit testing (required)
    static void test(int n){
         Percolation p1(n);
       for(int i=0; i<80;i++){
          p1.open(rand()%n,rand()%n);}
          p1.print();
        if(p1.percolates())cout<<"system percolates\n";
        cout<<"open no : "<<p1.numberOfOpenSites()<<endl;
        cout<<" 23 is full? "<<p1.isFull(2,3)<<endl;
        cout<<" 23 is open? "<<p1.isOpen(2,3)<<endl;
    }
    ~Percolation() {
        delete[] arr;
        arr = nullptr;
        delete[] size;
        size = nullptr;
    }
};
#endif
