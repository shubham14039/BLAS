#include <print>
#include <numbers>
#include <cmath>
#include "complex.hpp"

namespace complex{
    struct complex{
        float rl;
        float img;
    };

    struct complex* cadd(const struct complex *a, struct complex *b) noexcept {
        //add two complex numbers
        b->rl += a->rl;
        b->img += a->img;
        return b;
    }

    struct complex cmult(const struct complex *a, const struct complex *b) noexcept {
        //multiply two complex numbers
        return {
            (a->rl * b->rl) - (a->img * b->img),
            (a->rl * b->img) + (a->img * b->rl)
        };
    }

    struct complex* conj(struct complex *a) noexcept {
        //conjugate the complex number
        a->img *= -1;
        return a;
    }


    inline float cmag(const struct complex *a) noexcept {
        //find a complex number's magnitude
        float sum;
        sum = (a->rl * a->rl) + (a->img * a->img);
        return std::sqrt(sum);
    }

    inline float carg(const struct complex *a) noexcept {
        //find the argument of a complex number
        return std::atan2(a->img, a->rl) * (180/std::numbers::pi);
    }

    void cprint(const struct complex *a){
        //print the complex number
        std::print("Real: {}\n Img: {}i\n", a->rl, a->img);
    }
}
