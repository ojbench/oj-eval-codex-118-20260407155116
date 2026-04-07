#include <iostream>
#include <stdexcept>

// Exception class as specified
struct divided_by_zero final : std::exception {
public:
    divided_by_zero() = default;
    ~divided_by_zero() = default;
    const char *what() const noexcept override { return "Divided by zero!"; }
};

template <typename _Tp>
struct fraction {
private:
    _Tp num_;
    _Tp den_;

    static inline _Tp iabs(_Tp x) {
        return x < _Tp() ? -x : x;
    }

    static inline _Tp gcd_nonneg(_Tp x, _Tp y) {
        // x, y should be non-negative
        while (y != _Tp()) {
            _Tp r = x % y;
            x = y;
            y = r;
        }
        return x;
    }

    inline void normalize() {
        // Ensure denominator positive; reduce to simplest terms; 0 -> 0/1
        if (den_ < _Tp()) {
            num_ = -num_;
            den_ = -den_;
        }
        if (num_ == _Tp()) {
            // zero is 0/1
            den_ = _Tp(1);
            return;
        }
        _Tp a = iabs(num_);
        _Tp b = iabs(den_);
        _Tp g = gcd_nonneg(a, b);
        if (g != _Tp()) {
            num_ = num_ / g;
            den_ = den_ / g;
        }
    }

    template <typename T>
    static inline T fast_pow(T x, long long e) {
        T res = T(1);
        long long y = e;
        while (y) {
            if (y & 1LL) res *= x;
            x *= x;
            y >>= 1LL;
        }
        return res;
    }

public:
    // Constructors
    fraction() : num_(_Tp()), den_(_Tp(1)) {}
    fraction(_Tp x) : num_(x), den_(_Tp(1)) { normalize(); }
    fraction(_Tp x, _Tp y) : num_(x), den_(y) { normalize(); }

    // Arithmetic operators
    fraction operator+(const fraction &rhs) const {
        // (a/b) + (c/d) = (ad + cb) / bd
        fraction res;
        res.num_ = num_ * rhs.den_ + rhs.num_ * den_;
        res.den_ = den_ * rhs.den_;
        res.normalize();
        return res;
    }

    fraction operator-(const fraction &rhs) const {
        // (a/b) - (c/d) = (ad - cb) / bd
        fraction res;
        res.num_ = num_ * rhs.den_ - rhs.num_ * den_;
        res.den_ = den_ * rhs.den_;
        res.normalize();
        return res;
    }

    fraction operator*(const fraction &rhs) const {
        // (a/b) * (c/d) = (ac) / (bd)
        fraction res;
        res.num_ = num_ * rhs.num_;
        res.den_ = den_ * rhs.den_;
        res.normalize();
        return res;
    }

    fraction operator/(const fraction &rhs) const {
        // (a/b) / (c/d) = (ad) / (bc). Throw on c == 0
        if (rhs.num_ == _Tp()) throw divided_by_zero();
        fraction res;
        res.num_ = num_ * rhs.den_;
        res.den_ = den_ * rhs.num_;
        res.normalize();
        return res;
    }

    fraction operator^(long long e) const {
        // Handle 0^0 = 1; 0^negative -> throw; negative exponent -> invert
        if (e == 0) return fraction(_Tp(1));
        if (num_ == _Tp()) {
            if (e < 0) throw divided_by_zero();
            // e > 0
            return fraction(_Tp()); // 0
        }
        if (e > 0) {
            return fraction(fast_pow(num_, e), fast_pow(den_, e));
        } else { // e < 0
            long long pe = -e;
            return fraction(fast_pow(den_, pe), fast_pow(num_, pe));
        }
    }

    // Compound assignments
    fraction &operator+=(const fraction &rhs) { return *this = *this + rhs; }
    fraction &operator-=(const fraction &rhs) { return *this = *this - rhs; }
    fraction &operator*=(const fraction &rhs) { return *this = *this * rhs; }
    fraction &operator/=(const fraction &rhs) { return *this = *this / rhs; }
    fraction &operator^=(long long e) { return *this = (*this) ^ e; }

    // Conversions
    explicit operator double() const {
        return static_cast<double>(num_) / static_cast<double>(den_);
    }
    explicit operator bool() const { return num_ != _Tp(); }

    // Friends
    friend bool operator==(const fraction &a, const fraction &b) {
        return a.num_ == b.num_ && a.den_ == b.den_;
    }
    friend bool operator<(const fraction &a, const fraction &b) {
        // Cross multiplication safe under problem constraints
        return a.num_ * b.den_ < b.num_ * a.den_;
    }
    friend std::ostream &operator<<(std::ostream &os, const fraction &x) {
        os << x.num_ << '/' << x.den_;
        return os;
    }
};

