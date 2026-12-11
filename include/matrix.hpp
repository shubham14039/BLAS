#pragma once
// template <typename T>
struct matrix;

struct matrix madd(const struct matrix *a, struct matrix *b);

void mprint(const struct matrix *a) noexcept;

void mpopulate(struct matrix *a) noexcept;

void trans(struct matrix *a) noexcept;
