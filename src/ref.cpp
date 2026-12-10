#ifdef TEST
#include <utility>
#include "include/complex.hpp"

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

struct complex ref_cdotu(const struct complex *a, const struct complex *b, std::size_t n) noexcept {
    //unconjugated dot product of vectors containing complex numbers
    struct complex result{0, 0};
    for (std::size_t i = 0; i < n; ++i){
        struct complex temp = cmult(&a[i], &b[i]);
        result.rl += temp.rl;
        result.img += temp.img;
    }

    return result;
}

struct complex ref_cdotc(const struct complex *a, struct complex *b, std::size_t n) noexcept {
    //conjugated dot product of vectors containing complex numbers (one vector is conjugated. second parameter in this case)
    struct complex result{0,0};
    for (std::size_t i = 0; i < n; ++i){
        struct complex temp = cmult(&a[i], conj(&b[i]));
        result.rl += temp.rl;
        result.img += temp.img;
    }
    return result;
}

float ref_nrm2(const float *x, const float *y = nullptr, std::size_t n) noexcept { //TAG: FIX: passing default argument to a parameter autoamtically assuemes passing default arguments to later parameters. Even if you havent done it or never intended it to be done. So it will throw an error. The fix is either put the default parameter at the last or use overloading
    //calculates the eucleadian norm for a vector (or just eucleadian distance between two vectors)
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
}

float ref_asumc(const float *x, std::size_t n) noexcept {
    //L1 norm for complex vectors
}

void ref_swap(float *x, float *y) noexcept {
    //swap the two vectors in place
    //just swap the pointers
    std::swap(x, y);
}


//TAG: L2: Matrix Vector operations

auto ref_gemv(some imput parameters) noexcept {
    //general matrix vector multiply
}

auto ref_ger(some imput parameters) noexcept {
    //general rank 1 update
}

auto ref_cgeru(some imput parameters) noexcept {
    //rank 1 update for unconjugated complex
}

auto ref_cgerc(some imput parameters) noexcept {
    //rank 1 update for conjugated complex vectors
}

auto ref_sym(some input parameters) noexcept {
    //rank 1 update for symmetric matrix
}

auto ref_her(some input parameters) noexcept {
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

void ref_trps(some const matrix) noexcept {
    //transpose the input matrix
}

auto ref_gemm(some input parameters) noexcept {
    //general matrix multiply
}

auto ref_symm(some input parameters) noexcept {
    //symmetric matrix multiply
}

auto ref_hermm(some input parameters) noexcept {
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
