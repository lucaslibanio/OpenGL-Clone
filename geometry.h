#pragma once
#include <cmath>
#include <iostream>
#include <ostream>

// Operator overloading
template<int n> struct vec {
    double data[n] = {0};
    double& operator[] (const int index)   { return data[index]; }
    double  operator[] (const int index) const  { return data[index]; }
};

template <int n> std::ostream& operator<< (std::ostream& out, const vec<n>& v) {
    for (int i = 0; i < n - 1; i++) out << v[i] << " ";
    out << v[n - 1];
    return out;
}

// Dot product
template <int n> double operator* (const vec<n>& v1, const vec<n>& v2) {
    double result = 0;
    for (int i = 0; i < n; i++)
        result += v1[i] * v2[i];
    return result;
}

// Scalar product 
template <int n> vec<n> operator* (const vec<n>& v1, double scalar) {
    vec<n> v_res = v1;
    for (int i = 0; i < n; i++)
        v_res[i] *= scalar;
    return v_res;
}

template <int n> vec<n> operator* (double scalar, const vec<n>& v1) {
    return v1 * scalar;
}

template <int n> vec<n> operator/ (const vec<n>& v1, double scalar) {
    vec<n> v_res = v1;
    for (int i = 0; i < n; i++)
        v_res[i] /= scalar;
    return v_res;
}

template <int n> vec<n> operator/ (double scalar, const vec<n>& v1) {
    return v1 / scalar;
}

template <int n> vec<n> operator+ (const vec<n>& v1, const vec<n>& v2) {
    vec<n> v_res = v1;
    for (int i = 0; i < n; i++)
        v_res[i] += v2[i];
    return v_res;
}

template <int n> vec<n> operator- (const vec<n>& v1, const vec<n>& v2) {
    vec<n> v_res = v1;
    for (int i = 0; i < n; i++)
        v_res[i] -= v2[i];
    return v_res;
}

template<> struct vec<2> {
    double x = 0, y = 0;

    double& operator[] (const int index) {
        if (!index) return x;
        return y;
    }
    double operator[] (const int index) const {
        if (!index) return x;
        return y;
    }

};

template<> struct vec<3> {
    double x = 0, y = 0, z = 0;

    double& operator[] (const int index)  {
        if (!index) return x;
        if (index == 1) return y;
        return z;
    }

    double operator[] (const int index)  const {
        if (!index) return x;
        if (index == 1) return y;
        return z;
    }
};

template<> struct vec<4> {
    double x = 0, y = 0, z = 0, w = 0;

    double& operator[] (const int index)  {
        if (!index) return x;
        if (index == 1) return y;
        if (index == 2) return z;
        return w;
    }

    double operator[] (const int index)  const {
        if (!index) return x;
        if (index == 1) return y;
        if (index == 2) return z;
        return w;
    }
    // Ideia do cara
    vec<2> xy() const { return {x, y}; }
    vec<3> xyz() const { return {x, y, z}; }
};

typedef vec<2> vec2;
typedef vec<3> vec3;
typedef vec<4> vec4;

template <int n> double norm (const vec<n>& v) {
    // Já usando o dot product
    return std::sqrt(v * v);
}

template <int n> vec<n> normalized (const vec<n>& v) {
    return v / norm(v);
}

inline vec3 prod_vetorial (const vec3 v1, const vec3 v2) {
    vec3 ret;
    ret.x = v1.y * v2.z - v1.z * v2.y;
    ret.y = - (v1.x * v2.z - v1.z * v2.x);
    ret.z = v1.x * v2.y - v1.y * v2.x;
    return ret;
}


