//niave implementation of function without SIMD
//to test against neon kernel implementations
#ifdef TEST
#include <utility>
#include "include/complex.hpp"
#include "include/matrix.hpp"

//TAG: L1: Vector Vector operations
void ref_scal(float *x, const float a, std::size_t n) noexcept {
    //vector scaling in-place
    for(std::size_t i = 0; i < n; ++i){
        x[i] *= a;
    }
}

void ref_axpy(const float *x, float *y, const float a, std::size_t n) noexcept {
    //scaled vector addition
    for (std::size_t i = 0; i < n; ++i){
        y[i] = a*x[i] + y[i];
    }
}

float ref_dot(const float *x, const float *y, std::size_t n) noexcept {
    //dot product
    float sum = 0;
    for (std::size_t i = 0; i < n; ++i){
        sum += x[i] * y[i];
    }
    return sum;
}

//TAG: FIX: use pass by reference for passing vectors containing complex numbers
complex::complex ref_cdotu(const std::vector<complex::complex>& a, const std::vector<complex::complex>& b, std::size_t n) noexcept {
    //unconjugated dot product of vectors containing complex numbers
    complex::complex result{0, 0};
    for (std::size_t i = 0; i < n; ++i){
        complex::complex temp = complex::cmult(a[i], b[i]); //TAG: FIX: cmult accepts reference to the complex object 
        result.rl += temp.rl;
        result.img += temp.img;
    }

    return result;
}

//TAG: FIX: use pass by reference for passing vectors containing complex numbers
complex::complex ref_cdotc(const complex::complex *a, complex::complex *b, std::size_t n) noexcept {
    //conjugated dot product of vectors containing complex numbers (one vector is conjugated. second parameter in this case)
    complex::complex result{0,0};
    for (std::size_t i = 0; i < n; ++i){
        complex::complex temp = complex::cmult(&a[i], complex::conj(&b[i])); //TAG: FIX: both cmult and conj accept reference to the complex object
        result.rl += temp.rl;
        result.img += temp.img;
    }
    return result;
}

float ref_nrm2(const float *x, const float *y, std::size_t n) noexcept {
    //calculates the eucleadian norm for a vector
    if (x == nullptr || n == 0){
        return 0.0;
    }
    double nm = 0;
    for (std::size_t i = 0; i < n; ++i){
        nm += x[i] * x[i];
    }
    return std::sqrt(nm);
}

float ref_nrm2(const float *x, std::size_t n) noexcept {
    //calculates the eucleadian norm between vectors)
    if (x == nullptr || n == 0){
        return 0.0;
    }
    double nm = 0;
    for (std::size_t i = 0; i < n; ++i){
        nm += (x[i] - y[i])*(x[i] - y[i]);
    }
    return std::sqrt(nm);
}
float ref_asum(const float *x, std::size_t n) noexcept {
    //computes the L1 norm for a vector (Manhattan norm or taxixab norm)
    float sum;
    for (std::size_t i = 0; i < n; ++i){
        sum += x[i];
    }
    return sum;
}

float ref_asum(const float *x, const float *y, std::size_t n) noexcept {
    //computes the L1 norm between two vectors (Manhattan norm or taxixab norm)
    float sum;
    for (std::size_t i = 0; i < n; ++i){
        sum += x[i] - y[i];
    }
    return sum;
}

float ref_asumc(const struct complex *a, std::size_t n) noexcept {
    //L1 norm for complex vectors
    float sum;
    for (std::size_t i = 0; i < n; ++i){
        sum += complex::cmag(a);
    }
    return sum;
}

//TAG: FIX: fix it {What does it actually measns to find the norm betweeen two complex vectors. figure out that first}
float ref_asumc(const struct complex *a, const struct complex *b, std::size_t n) noexcept {
    //L1 norm between two complex vectors
    float sum;
    for (std::size_t i = 0; i < n; ++i){
        sum += complex::cmag(a);
    }
    return sum;
}
void ref_swap(float *x, float *y) noexcept {
    //swap the two vectors in place
    //just swap the pointers
    std::swap(x, y);
}


//TAG: L2: Matrix Vector operations

//TAG: FIX: use pass by reference for matrices
std::vector<float> ref_gemv(const struct matrix *a, const float *b){
    //general matrix vector multiply
    if (a->cols != b.size()){
        throw std::invalid_argument("Incompatible dimensions for matrix * vector");
    }
    std::vector<float> res(a->rows, 0.0f);
    for (std::size_t i = 0; i < a->rows; ++i){
        for (std::size_t j = 0; j < b.size(); ++j){
            res[i] += a->data[i + j] * b[j];
        }
    }
    return res;
}

//TAG: FIX: use pass by reference for matrices
std::vector<float> ref_gevm(const float *a, const struct matrix *b){
    //general vector matrix multiply
    if (a.size() != b->rows){
        throw std::invalid_argument("Incompatible dimensions for vector * matrix");
    }
    std::vector<float> res(b->cols, 0.0f);
    for (std::size_t i = 0; i < a.size(); ++i){
        //TAG: FIX: if we could transpose the matrix then it would be easier
        for (std::size_t j = 0; j < b->cols; ++j){
            res[j] += a[i] * b[i] //TAG: FIX: fix this
        }

    }
}

matrix ref_ger(const struct matrix *a, const float *b, const float *c){
    //general rank 1 update
}

matrix ref_cgeru(some imput parameters) noexcept {
    //rank 1 update for unconjugated complex
}

matrix ref_cgerc(some imput parameters) noexcept {
    //rank 1 update for conjugated complex
}

matrix ref_sym(some input parameters) noexcept {
    //rank 1 update for symmetric matrix
}

matrix ref_her(some input parameters) noexcept {
    //rank 1 update for hermitian matrix (complex symmetric)
}


auto ref_sym2(some input parameters) noexcept {
    //rank 2 update for symmetric matrix
}

auto ref_her2(some input parameters) noexcept {
    //rank 2 update for hermitian matrix (complex symmetric)
}

auto ref_trsv(some input parameters) noexcept {
    //traingular solve
}

auto ref_symv(const float *x, some other parameter) noexcept {
    //symmetric matrix vector multiply
}

auto ref_herv(const float *x, some other parameter) noexcept {
    //hermitian matrix vector multiply
}

auto ref_trmv(some input parameters) noexcept {
    //traingular matric vector multiply
}


//TAG: L3: Matrix Matrix operations

void ref_trps(struct matrix *a) noexcept {
    //transpose the input matrix
}

matrix ref_gemm(const struct matrix *a, const struct matrix *b) noexcept {
    //general matrix multiply
}

struct matrix ref_symm(const struct matrix *a, const struct matrix *b) noexcept {
    //symmetric matrix multiply
}

matrix ref_hermm(const struct matrix *a, const struct matrix *b) noexcept {
    //hermitian matrix multiply
}

auto ref_syrk(some params) noexcept {
    //symmetric rank k updates for matrices
}

auto ref_herk(some params) noexcept {
    //hermitian rank k updates for matrices
}


auto ref_syr2k(some params) noexcept {
    //symmetric rank 2k updates for matrices
}

auto ref_her2k(some params) noexcept {
    //hermitian rank 2k updates for matrices
}

void ref_trmm(some const params) noexcept {
    //matrix multiply of one triangular and one general matrix
}

void ref_trsm(some const params) noexcept {
    //triangular matrix solve
}

#endif
