#ifndef PERCOLATIONQF_HPP
#define PERCOLATIONQF_HPP
#include<iostream>
#include<stdexcept>
#include <iomanip>
using namespace std;
class PercolationQF {
    int** arr;
    int N;
    int top=-5;
    int bot=-10;
    int count =0;
public:
    // creates n-by-n grid, with all sites initially blocked
    PercolationQF(int n){
        if(n<=0){throw invalid_argument("N out of range");
             return;}
             N=n;
         arr = new int*[n]; 
        for (int i=0; i<n; i++) {
            arr[i] = new int[n];
        }
        for(int i =0; i< N ; i++){
            for(int j =0; j< N ; j++){
                arr[i][j]= -1;
            }
        }
    } 
    void unite(int r1,int c1,int r2,int c2){
      if(arr[r1][c1]==arr[r2][c2])return;
        int x =arr[r1][c1];
        int y =arr[r2][c2];
        int a;
        if(x==-5||y==-5)a=-5;
        else if (x==-10||y==-10)a=-10;
        else a=x;
                for(int i =0; i< N ; i++){
            for(int j =0; j< N ; j++){
                if(arr[i][j]==y||arr[i][j]==x)
                arr[i][j]= a;
            }
        }
    }
    // opens the site (row, col) if it is not open already
    void open(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return;}
        if(arr[row][col]!=-1)return;
        count++;
        if(row==0)arr[row][col]=-5;//top
        else if(row==N-1)arr[row][col]=-10;//bottom
        else arr[row][col] =(N*row)+col;
        if(row>0&&arr[row-1][col]!=-1)unite(row-1,col,row,col);
        if(row<N-1&&arr[row+1][col]!=-1)unite(row+1,col,row,col);
        if(col>0&&arr[row][col-1]!=-1)unite(row,col-1,row,col);
        if (col<N-1&&arr[row][col+1]!=-1)unite(row,col+1,row,col);
    }
    // is the site (row, col) open?
    bool isOpen(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return false;}
        return arr[row][col] !=-1;
    }
    
    // is the site (row, col) full?
    bool isFull(int row, int col){
        if(row>=N||col>=N||row<0||col<0){throw invalid_argument("N out of range"); return false;}
        if(arr[row][col]==-5)return true;
        return false;
    }
    
    // returns the number of open sites
    int numberOfOpenSites(){
 return count;
    }
    
    // does the system percolate?
    bool percolates(){
              for(int i =0; i< N ; i++){
            if(isFull(N-1,i))return true;
        }
        return false;
    }
        void print(){
        for(int i =0; i< N ; i++){
            for(int j =0; j< N ; j++){
                cout<<setw(3)<<arr[i][j]<<"  ";
            }
            cout<<endl;
        }
    }
    // unit testing (required)
    static void test(int n){
         Percolation p1(n);
       for(int i=0; i<100;i++){
          p1.open(rand()%n,rand()%n);}
          p1.print();
        if(p1.percolates())cout<<"system percolates\n";
        cout<<"open no : "<<p1.numberOfOpenSites()<<endl;
        cout<<" 23 is full? "<<p1.isFull(2,3)<<endl;
        cout<<" 23 is open? "<<p1.isOpen(2,3)<<endl;
    }
    ~PercolationQF() {
        delete[] arr;  
        arr = nullptr;
}
};
#endif
