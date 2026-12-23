#include "matmul.h"
#include <stdexcept>

namespace tiny_llm {

    void dim_check_matmul(const std::vector<std::vector<float>>& matrixA,
                        const std::vector<std::vector<float>>& matrixB){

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
    std::vector<std::vector<float>> matmul(
        const std::vector<std::vector<float>>& a,
        const std::vector<std::vector<float>>& b) {
        dim_check_matmul(a,b);
        std::vector<std::vector<float>> result;
        result.reserve(a.size());
        for(std::size_t i = 0;i<a.size();i++){
            result.push_back(std::vector<float>());
            result[0].reserve(b[0].size());
            for(std::size_t k=0; k<b[0].size();k++){
                float res = 0;
                for(std::size_t j=0;j<b.size();j++){
                    res+= a[i][j]*b[j][k];
                }
                result[i].push_back(res);
            }
        }
        return result;
    }
}
