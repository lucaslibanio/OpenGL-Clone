#pragma once
#include <ostream>

template<int n> struct vec {
    double data[n] = {0};
    double& operator[] (const int index)   { return data[index]; }
    double  operator[] (const int index) const  { return data[index]; }
};

// Definir como printa com << 
template <int n> std::ostream& operator<< (std::ostream& out, const vec<n>& v) {
    for (int i = 0; i < n - 1; i++) out << v[i] << " ";
    out << v[n - 1];
    return out;
}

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

typedef vec<3> vec3;
