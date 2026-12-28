#include <vector>
#include "matrix.hpp"

//TAG: FIX: only integers (signed and unsigned), floats (signed and unsigned), doubles(signed and unsigned), and complex numbers allowed
// template <typename T>
struct matrix{
    std::size_t rows;
    std::size_t cols;
    std::vector<float> data;

    matrix(std::size_t r, std::size_t c, float init_val = 0.0f) : rows(r), cols(c), data(r*c, init_val) {}

    matrix(std::initializer_list<std::initializer_list<int>> rows_list) : 
        rows(rows_list.size()), cols(rows_list.size() > 0 ? rows_list.begin()->size() : 0), data(rows * cols, 0.0f) {
            std::size_t r = 0;
            for (const auto& row : rows_list){
                if (row.size()!= cols){
                    throw std::invalid_argument("Ragged rows in matrix initialiser");
                }
                std::copy(row.begin(), row.end(), data.begin() + r * cols);
                ++r;
            }
        }

    float& at(std::size_t r, std::size_t c) {
        return *(data.data() + (r*cols) + c);
    }

    const float& at(std::size_t r, std::size_t c) const {
        return *(data.data() + (r*cols) + c);
    }
};


struct matrix madd(const struct matrix *a, const struct matrix *b){
    //add two matrics together after cheking the number of rows and the number of columns in both matrices are equal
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
    // print the underlying matrix in grid form
     for (std::size_t i = 0; i < a->rows; ++i){
         for (std::size_t j = 0; j < a->cols; ++j){
             std::cout << a->data[i * a->cols + j] << " ";
         }
         std::cout << '\n';
     }
}

struct matrix trans(struct matrix *a) noexcept {
    //transpose the matrix
    struct matrix res(a->rows, a->cols, 0.0f);
    //TAG: IMPLEMENT:
    return res;
}
