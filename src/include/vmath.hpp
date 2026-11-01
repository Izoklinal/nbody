#pragma once
#include <cmath>
#include <iostream>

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

    // other operations
    T magnitude_sqr() {
        return this->x*this->x + this->y*this->y;
    }

    T magnitude() {
        return sqrt(magnitude_sqr());
    }

    T distance(vec2 a) {
        return (*this - a).magnitude();
    }

    T radian() {
        return atan2(this->y, this->x);
    }

    T angle() {
        return this->radian() * 180 / 3.1415926;
    }

    T dot(vec2 a) {
        return this->x*a.x + this->y*a.y;
    }

    void normalize() {
        T mag = this->magnitude();
        *this /= mag;
    }

    vec2 normalized() {
        T mag = this->magnitude();
        return *this / mag;
    }

    vec2 reflect(vec2 axis) {
        axis.normalize();
        return axis * (this->dot(axis)*2) - *this;
    }
};

}