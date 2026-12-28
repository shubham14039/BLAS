#pragma once

namespace complex{
    struct complex;

    //multiply two complex numbers
    struct complex cmult(const struct complex& a, const struct complex& b) noexcept;

    //conjugate the complex number
    void conj(struct complex& a) noexcept;

    //find a complex number's magnitude
    inline float cmag(const struct complex& a) noexcept;

    //print the complex number 
    void helper_cprint(const struct complex& a) noexcept;

    //print the complex vector
    void helper_cvprint(const std::vector<struct complex>& a, std::size_t n) noexcept;
}

