#include "matmul.h"
#include <stdexcept>

namespace tiny_llm {

    void dim_check_matmul(const Matrix& matrixA,
                        const Matrix& matrixB){

        if (matrixA.size() == 0 || matrixB.size() == 0) {
            if (!(matrixA.size() ^ matrixB.size()))return; // if both are empty its valid
            else throw std::invalid_argument("tensor size dont match");
        }
        if(matrixA[0].size()!=matrixB.size())throw std::invalid_argument("tensor size dont match");
        for(std::size_t i=0;i<matrixA.size();i++){
            if(matrixA[i].size()!=matrixA[0].size())throw std::invalid_argument("tensor size dont match");
		}
        for (std::size_t i = 0; i < matrixB.size(); i++) {
            if (matrixB[i].size() != matrixB[0].size()) throw std::invalid_argument("tensor size dont match");
		}
    }

    bool areBothEmpty(const Matrix& a, const Matrix& b)
    {
        return a.empty() && b.empty();
    }

    Matrix matmul(
        const Matrix& a,
        const Matrix& b) {
        if (areBothEmpty(a, b)) {
            return {};
        }
        dim_check_matmul(a,b);
        Matrix result(a.size(),std::vector<float>(b[0].size()));
        for(std::size_t i = 0;i<a.size();i++){
            for(std::size_t k=0; k<b[0].size();k++){
                float res = 0;
                for(std::size_t j=0;j<b.size();j++){
                    res+= a[i][j]*b[j][k];
                }
                result[i][k]=res;
            }
        }
        return result;
    }

    Matrix matmul_ijk(
        const Matrix& a,
        const Matrix& b) {
        if (areBothEmpty(a,b)) {
            return {};
        }
        dim_check_matmul(a,b);
        Matrix result(a.size(),std::vector<float>(b[0].size()));
        for(std::size_t i = 0;i<a.size();i++){
            for(std::size_t j=0; j<b.size();j++){
                for(std::size_t k=0;k<b[0].size(); k++) {
                    result[i][k]+= a[i][j]*b[j][k];
                }
            }
        }
        return result;
    }
}
