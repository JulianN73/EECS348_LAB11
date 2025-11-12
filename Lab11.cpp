#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

class Matrix {
private:
    int N;
    vector<vector<int>> data;

public:
    
    Matrix(int size) : N(size), data(size, vector<int>(size)) {}
    

    Matrix(const Matrix& other) : N(other.N), data(other.data) {}
    
 
    ~Matrix() {}
    

    int getSize() const { return N; }

    int& at(int i, int j) { return data[i][j]; }
    const int& at(int i, int j) const { return data[i][j]; }
    
  
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (int i = 0; i < m.N; i++) {
            for (int j = 0; j < m.N; j++) {
                os << setw(4) << m.data[i][j];
            }
            os << endl;
        }
        return os;
    }
};


void readMatrices(const string& filename, Matrix& A, Matrix& B) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }
    int N;
    file >> N;
    A = Matrix(N);
    B = Matrix(N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> A.at(i, j);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> B.at(i, j);
    file.close();
}

Matrix operator+(const Matrix& A, const Matrix& B) {
    if (A.getSize() != B.getSize()) {
        cerr << "Error: Matrix sizes do not match for addition!" << endl;
        exit(1);
    }
    Matrix C(A.getSize());
    for (int i = 0; i < A.getSize(); i++)
        for (int j = 0; j < A.getSize(); j++)
            C.at(i, j) = A.at(i, j) + B.at(i, j);
    return C;
}


Matrix operator*(const Matrix& A, const Matrix& B) {
    if (A.getSize() != B.getSize()) {
        cerr << "Error: Matrix sizes do not match for multiplication!" << endl;
        exit(1);
    }
    Matrix C(A.getSize());
    for (int i = 0; i < A.getSize(); i++)
        for (int j = 0; j < A.getSize(); j++)
            for (int k = 0; k < A.getSize(); k++)
                C.at(i, j) += A.at(i, k) * B.at(k, j);
    return C;
}


void diagonalSums(const Matrix& M) {
    int N = M.getSize();
    int mainSum = 0, antiSum = 0;
    for (int i = 0; i < N; i++) {
        mainSum += M.at(i, i);
        antiSum += M.at(i, N - 1 - i);
    }
    cout << "Main diagonal sum: " << mainSum << endl;
    cout << "Anti-diagonal sum: " << antiSum << endl << endl;
}


Matrix swapRows(Matrix M, int r1 = 0, int r2 = 1) {
    int N = M.getSize();
    if (r1 < 0 || r1 >= N || r2 < 0 || r2 >= N) {
        cerr << "Invalid row index!" << endl;
        return M;
    }
    for (int j = 0; j < N; j++) {
        swap(M.at(r1, j), M.at(r2, j));
    }
    return M;
}


Matrix swapColumns(Matrix M, int c1 = 0, int c2 = 1) {
    int N = M.getSize();
    if (c1 < 0 || c1 >= N || c2 < 0 || c2 >= N) {
        cerr << "Invalid column index!" << endl;
        return M;
    }
    for (int i = 0; i < N; i++) {
        swap(M.at(i, c1), M.at(i, c2));
    }
    return M;
}


Matrix updateElement(Matrix M, int row = 0, int col = 0, int value = 100) {
    int N = M.getSize();
    if (row < 0 || row >= N || col < 0 || col >= N) {
        cerr << "Invalid position!" << endl;
        return M;
    }
    M.at(row, col) = value;
    return M;
}

int main() {
    Matrix A(0), B(0); 
    readMatrices("input.txt", A, B);

    cout << "Matrix A:\n" << A;
    cout << "Matrix B:\n" << B;

    cout << "Task 2: A + B\n" << (A + B);

    cout << "Task 3: A * B\n" << (A * B);

    cout << "Task 4: Diagonal sums of A\n";
    diagonalSums(A);

    cout << "Task 5: Swap rows 0 and 2 in A\n" << swapRows(A, 0, 2);

    cout << "Task 6: Swap columns 1 and 3 in A\n" << swapColumns(A, 1, 3);

    cout << "Task 7: Update A[1][1] = 99\n" << updateElement(A, 1, 1, 99);

    return 0;
}