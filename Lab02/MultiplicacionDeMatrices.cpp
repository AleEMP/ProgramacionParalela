#include <iostream>
#include <vector>
#include <chrono> 

using namespace std;

int const MAX= 1000;
double A[MAX][MAX], x[MAX], y[MAX];

void libro1 (){
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            y[i] += A[i][j]*x[j];
}

void libro2(){
    for (int j = 0; j < MAX; j++)
        for (int i = 0; i < MAX; i++)
            y[i] += A[i][j]*x[j];
}

void multi_nor(const vector<vector<int>>& A, 
    const vector<vector<int>>& B, 
    vector<vector<int>>& C, 
    int n) {
    for (int i = 0; i < n; ++i) {          
        for (int j = 0; j < n; ++j) {      
            for (int k = 0; k < n; ++k) {  
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

void multi_bloques(const vector<vector<int>>& A, 
    const vector<vector<int>>& B, 
    vector<vector<int>>& C, 
    int n, 
    int tamanoBloque)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i += tamanoBloque) {
        for (int j = 0; j < n; j += tamanoBloque) {
            for (int k = 0; k < n; k += tamanoBloque) {
                for (int ii = i; ii < min(i + tamanoBloque, n); ++ii) {
                    for (int jj = j; jj < min(j + tamanoBloque, n); ++jj) {
                        for (int kk = k; kk < min(k + tamanoBloque, n); ++kk) {
                            C[ii][jj] += A[ii][kk] * B[kk][jj];
                        }
                    }
                }
            }
        }
    }
}

int main(){

    for(int i = 0; i < MAX; i++) {
        x[i] = 1.0;
        y[i] = 0.0;
        for(int j = 0; j < MAX; j++) {
            A[i][j] = 1.0;
        }
    }
/*
    auto start1 = chrono::high_resolution_clock::now();
    libro1();
    auto end1 = chrono::high_resolution_clock::now();
    chrono::duration<double> diff1 = end1 - start1;
    cout << "libro1 por filas:    " << diff1.count() << " s" << endl;
*/
    //for(int i = 0; i < MAX; i++) y[i] = 0.0;


    auto start2 = chrono::high_resolution_clock::now();
    libro2();
    auto end2 = chrono::high_resolution_clock::now();
    chrono::duration<double> diff2 = end2 - start2;
    cout << "libro2 por columnas:  " << diff2.count() << " s" << endl;
    cout << endl;
/*
    int n = 256; 
    int tamanoBloque = 64; 

    vector<vector<int>> MatA(n, vector<int>(n, 1));
    vector<vector<int>> MatB(n, vector<int>(n, 1));
    vector<vector<int>> MatC_nor(n, vector<int>(n, 0));
    vector<vector<int>> MatC_bloq(n, vector<int>(n, 0));
*/
/*
    auto start3 = chrono::high_resolution_clock::now();
    multi_nor(MatA, MatB, MatC_nor, n);
    auto end3 = chrono::high_resolution_clock::now();
    chrono::duration<double> diff3 = end3 - start3;
    cout << "multi_nor:              " << diff3.count() << " s" << endl;
*/
/*
    auto start4 = chrono::high_resolution_clock::now();
    multi_bloques(MatA, MatB, MatC_bloq, n, tamanoBloque);
    auto end4 = chrono::high_resolution_clock::now();
    chrono::duration<double> diff4 = end4 - start4;
    cout << "multi_bloques:   " << diff4.count() << " s" << endl;
*/
    return 0;
}