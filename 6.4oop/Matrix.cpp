#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

template <typename T>
class Matrix {
private:
    T** data;    
    int rows;       
    int cols;      

    void allocateMemory() {
        data = new T * [rows];
        for (int i = 0; i < rows; ++i) {
            data[i] = new T[cols](); 
        }
    }

    void freeMemory() {
        for (int i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
    }

public:
    Matrix(int r, int c) : rows(r), cols(c) {
        if (r <= 0 || c <= 0) throw invalid_argument("Dimensions must be positive");
        allocateMemory();
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        allocateMemory();
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    ~Matrix() {
        freeMemory();
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            freeMemory();
            rows = other.rows;
            cols = other.cols;
            allocateMemory();
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
        return *this;
    }

    Matrix operator*(T scalar) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.data[i][j] = data[i][j] * scalar;
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (cols != other.rows) {
            throw runtime_error("Dimension error: Columns of A must match rows of B");
        }
        Matrix result(rows, other.cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < other.cols; ++j) {
                result.data[i][j] = 0;
                for (int k = 0; k < cols; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    friend ostream& operator<<(ostream& os, const Matrix& m) {
        for (int i = 0; i < m.rows; ++i) {
            for (int j = 0; j < m.cols; ++j) {
                os << setw(4) << m.data[i][j] << " ";
            }
            os << endl;
        }
        return os;
    }

    friend istream& operator>>(istream& is, Matrix& m) {
        cout << "Enter matrix elements (" << m.rows << "x" << m.cols << "):" << endl;
        for (int i = 0; i < m.rows; ++i) {
            for (int j = 0; j < m.cols; ++j) {
                cout << "Element [" << i << "][" << j << "] = ";
                is >> m.data[i][j];
            }
        }
        return is;
    }
};

int main() {
    try {
        cout << "--- Demonstration with 'int' type ---" << endl;
        Matrix<int> A(2, 3);
        cin >> A;

        Matrix<int> B(3, 2);
        cin >> B;

        cout << "Matrix A:" << endl << A;
        cout << "Matrix B:" << endl << B;

        Matrix<int> C = A * B;
        cout << "Result A * B (2x2 Matrix):" << endl << C;

        Matrix<int> D = A * 5;
        cout << "Result A * 5:" << endl << D;

        cout << "\n--- Demonstration with 'double' type ---" << endl;
        Matrix<double> F(2, 2);
        cout << "Empty double matrix 2x2 (default initialization):" << endl << F;

    }
    catch (const exception& e) {
        cerr << "Error occurred: " << e.what() << endl;
    }

    return 0;
}