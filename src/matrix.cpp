#include <vector>
#include "matrix.hpp"

//TAG: FIX: only integers (signed and unsigned), floats (signed and unsigned), doubles(signed and unsigned), and complex numbers allowed
// template <typename T>
struct matrix{
    std::size_t rows;
    std::size_t cols;
    std::vector<float> data;

    matrix(std::size_t r, std::size_t c, float init_val = 0.0f) : rows(r), cols(c), data(r*c, init_val) {}

    float& at(std::size_t r, std::size_t c) {
        return *(data.data() + (r*cols) + c);
    }

    const float& at(std::size_t r, std::size_t c) const {
        return *(data.data() + (r*cols) + c);
    }
};


struct matrix madd(const struct matrix *a, const struct matrix *b){
    //add two matrics together after cheking the number of rows and the number of columns in both matrices are together
    if (a->rows != b->rows || a->cols != b->cols){
        throw std::invalid_argument("Rows and Columns do not match!");
    }

    struct matrix res(a->rows, a->cols, 0.0f);
    for (std::size_t i = 0; i < a->rows * a->cols; ++i){
        res.data[i] = a->data[i] + b->data[i];
    }
    return res;
}

void mprint(const struct matrix *a) noexcept {
    print the underlying matrix in grid form
     for (std::size_t i = 0; i < a->rows*a->cols; ++i){
         std::cout << '\n' << a[i] << '\n' << std::endl;
     }
}

void mpopulate(struct matrix *a) noexcept {
    //populate the matrix with whatever data you have
}

void trans(struct matrix *a) noexcept {
    //transpose the matrix
}
