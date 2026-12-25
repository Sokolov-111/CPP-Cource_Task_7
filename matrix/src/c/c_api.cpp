#include "c_api.h"
#include <src/matrix.h>

// Создание интерфейса для языка C в библиотеке
// Динамическая библиотека подключается к программе
// + в процессе работы, для этого прописывается интерфейс
// Для разработки дианмической библиотеки на C++ - она подключается через язык C

struct Matrix : public math::Matrix
{
public:
    Matrix(const struct math::Matrix &M) : math::Matrix(M){};
};

Matrix MATRIXLIB_EXPORT * math_createMatrix(int rows, int cols)
{
    return new Matrix(math::Matrix(rows, cols));
}

void MATRIXLIB_EXPORT math_deleteMatrix(Matrix *m)
{
    delete m;
}

real MATRIXLIB_EXPORT math_get(Matrix *M, int row, int col)
{
    return M->operator()(row, col);
}

void MATRIXLIB_EXPORT math_set(Matrix *M, int row, int col, real val)
{
    M->operator()(row, col) = val;
}

Matrix MATRIXLIB_EXPORT *math_add(const Matrix *A, const Matrix *B)
{
    return new Matrix(*A + *B);
}

Matrix MATRIXLIB_EXPORT *math_substract(const Matrix *A, const Matrix *B)
{
    return new Matrix(*A - *B);
}

Matrix MATRIXLIB_EXPORT *math_dot(const Matrix *A, const Matrix *B)
{
    return new Matrix(*A * *B);
}

void MATRIXLIB_EXPORT math_print(const Matrix *M)
{
    M->print();
}
