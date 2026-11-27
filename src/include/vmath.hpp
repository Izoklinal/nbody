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

    void operator=(vec2 a) {
        this->x = a.x;
        this->y = a.y;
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

    vec2 direction(vec2 a) {
        return (a - *this).normalized();
    }

    T radian() {
        return atan2(this->y, this->x);
    }

    T angle() {
        return this->radian() * 180 / 3.1415926;
    }

    void left_normal() {
        T temp = this->x;
        this->x = -this->y;
        this->y = temp;
    }

    vec2 left_normalized() {
        return vec2{ -this->y, this->x };
    }

    void right_normal() {
        T temp = this->x;
        this->x = this->y;
        this->y = -temp;
    }
    
    vec2 right_normalized() {
        return vec2{ this->y, -this->x };
    }

    T dot(vec2 a) {
        return this->x*a.x + this->y*a.y;
    }

    static T dot(vec2 a, vec2 b) {
        return a.x*b.x + a.y*b.y;
    }

    T cross(vec2 a) {
        return this->y*a.x - this->x*a.y;
    }

    void rotate(float rad) {
        vec2 angle = vec2{ cos(rad), sin(rad) };
        T x = this->dot(angle);
        T y = this->cross(angle);
        this->x = x;
        this->y = y;
    }

    vec2 rotated(float rad) {
        vec2 angle = vec2{ cos(rad), sin(rad) };
        return vec2{ this->dot(angle), this->cross(angle) };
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

    void lerp(vec2 dest, float t) {
        *this += (dest * t);
    }

    vec2 lerp(vec2 start, vec2 dest, float t) {
        start += dest * t;
        return start;
    }
};

}