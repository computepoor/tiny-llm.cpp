#include "matvec.h"
#include "dot_product.h"
#include <stdexcept>

namespace tiny_llm {
void dim_check_matvec(const std::vector<std::vector<float>>& matrix,
                          const std::vector<float>& vector){
    if(matrix.size()==0 && vector.size()!=0)throw std::invalid_argument("tensor size dont match");
    for(std::size_t row=0;row<matrix.size();row++){
        if(matrix[row].size()!=vector.size())
            throw std::invalid_argument("tensor size dont match");
    }
}
std::vector<float> matvec(const std::vector<std::vector<float>>& matrix,
                          const std::vector<float>& vector) {
    
    dim_check_matvec(matrix,vector);   
    std::vector<float> result;
    result.reserve(matrix.size());
    for(std::size_t row=0;row<matrix.size();row++){
        float res = 0;
		result.push_back(dot_product(matrix[row],vector));
    }
    return result;
}
}
