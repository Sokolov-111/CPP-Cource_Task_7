#include "src/matrix.h"
#include "src/c/c_api.h"

using namespace std;

int main()
{
    Matrix* m = math_createMatrix(3, 3);

    math_set(m, 2, 2, 10);
    
    math_set(m, 1, 1, 5);

    math_print(m);
    
    math_deleteMatrix(m);
    
    return 0;
}