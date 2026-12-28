#include <print>
#include <numbers>
#include <cmath>
#include "complex.hpp"

namespace complex{
    struct complex{
        float rl;
        float img;
    };

    //multiply two complex numbers
    struct complex cmult(const struct complex& a, const struct complex& b) noexcept {
        return {
            (a.rl * b.rl) - (a.img * b.img),
            (a.rl * b.img) + (a.img * b.rl)
        };
    }

    //conjugate the complex number
    //TAG: X: modifying the actual object
    void conj(struct complex& a) noexcept {
        a.img *= -1;
    }

    //find a complex number's magnitude
    inline float cmag(const struct complex& a) noexcept {
        float sum;
        sum = (a.rl * a.rl) + (a.img * a.img);
        return std::sqrt(sum);
    }

    //print the complex number
    void helper_cprint(const struct complex& a) noexcept {
        std::print("Real: {}\n Img: {}i\n", a.rl, a.img);
    }

    //print the complex vector
    void helper_cvprint(const std::vector<struct complex>& a, std::size_t n) noexcept { //ref used to avoid checking for nullptr
        for (std::size_t i = 0; i < n; ++i){
            std::print("{} {}i\n", a[i].rl, a[i].img);
        }
    }
}
