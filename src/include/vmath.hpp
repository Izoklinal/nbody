#pragma once

namespace vmath {

template <typename T>
struct vec2
{
    T x, y;

    void null() {
        this->x = 0;
        this->y = 0;
    }
    
    // addition
    void operator+=(vec2 a) {
        this->x += a.x;
        this->y += a.y;
    }

    void operator+=(T a) {
        this->x += a;
        this->y += a;
    }

    vec2 operator+(vec2 a) {
        return vec2{ this->x + a.x, this->y + a.y };
    }

    vec2 operator+(T a) {
        return vec2{ this->x + a, this->y + a };
    }

    // subtraction
    void operator-=(vec2 a) {
        this->x -= a.x;
        this->y -= a.y;
    }

    void operator-=(T a) {
        this->x -= a;
        this->y -= a;
    }

    vec2 operator-(vec2 a) {
        return vec2{ this->x - a.x, this->y - a.y };
    }

    vec2 operator-(T a) {
        return vec2{ this->x - a, this->y - a };
    }

    // division
    void operator/=(vec2 a) {
        this->x /= a.x;
        this->y /= a.y;
    }

    void operator/=(T a) {
        this->x /= a;
        this->y /= a;
    }

    vec2 operator/(vec2 a) {
        return vec2{ this->x / a.x, this->y / a.y };
    }

    vec2 operator/(T a) {
        return vec2{ this->x / a, this->y / a };
    }

    // multiplication
    void operator*=(vec2 a) {
        this->x *= a.x;
        this->y *= a.y;
    }

    void operator*=(T a) {
        this->x *= a;
        this->y *= a;
    }

    vec2 operator*(vec2 a) {
        return vec2{ this->x * a.x, this->y * a.y };
    }

    vec2 operator*(T a) {
        return vec2{ this->x * a, this->y * a };
    }
};

}