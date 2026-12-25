#include <iostream>
#include "src/matrix.h"


using namespace std;

int main()
{
    math::Matrix m(3, 3);
    m(0, 0) = 1.;
    m(1, 1) = 1.;
    m(2, 2) = 1.;

    math::Matrix m1(3, 3);
    m1(0, 0) = 5.;
    m1(1, 1) = 5.;
    m1(2, 2) = 5.;

    cout << "Matrix M:" << endl;
    m.print();

    cout << "Matrix M1:" << endl;
    m1.print();

    cout << "Matrix sum:" << endl;
    math::Matrix m2 = m + m1;
    m2.print();

    cout << "Matrix devide:" << endl;
    math::Matrix m3 = m - m1;
    m3.print();

    cout << "Matrix dot:" << endl;
    math::Matrix m4 = m * m1;
    m4.print();

    return 0;
}