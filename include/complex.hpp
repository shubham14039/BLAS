#pragma once

namespace complex{
    struct complex;
    struct complex* cadd(const struct complex *a, struct complex *b) noexcept;

    struct complex cmult(const struct complex *a, const struct complex *b) noexcept;

    struct complex* conj(struct complex *a) noexcept;

    inline float norm(const struct complex *a) noexcept;

    inline float carg(const struct complex *a) noexcept;

    void cprint(const struct complex *a);
}

