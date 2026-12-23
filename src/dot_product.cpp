#include "dot_product.h"
#include <stdexcept>

namespace tiny_llm {

float dot_product(const std::vector<float>& a, const std::vector<float>& b) {
    if(a.size()!=b.size())
        throw std::invalid_argument("tensor size dont match");
    float sum = 0.0;
    auto a_itr = a.begin();
    auto b_itr = b.begin();
    while(a_itr!=a.end()){
        sum+= (*a_itr)*(*b_itr);
        ++a_itr;
        ++b_itr;
    }
    return sum;
}

}
