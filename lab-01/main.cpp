#include <iostream>
#include <vector>
#include <format>
#include <compare>
#include <cassert>
#include <cstdlib>
#include <cmath>


struct TimeParts {
    long long d, h, m, s;
};


TimeParts TimeCalc(long long sec) {
    TimeParts t;
    long long total_sec = std::abs(sec);
    
    t.d = total_sec / (24*3600);
    t.h = total_sec / 3600 - t.d*24;
    t.m = total_sec / 60 - t.h*60;
    t.s = total_sec % 60;
    
    return t;
}


class Time {
    private:
    long long total_seconds;

    public:
    explicit Time(long long t);
    // Time(const TimeSpan& ts) {
    //     total_seconds = ts.getTotalSeconds();
    // }

    long long getTotalSeconds() const;
};

Time::Time(long long t) {
    total_seconds = t;
}

long long Time::getTotalSeconds() const {
    return total_seconds;
}


class TimeSpan {
    private:

    long long total_seconds;

    public:
    TimeSpan(long long s) {
        total_seconds = s;

    }

    long long getTotalSeconds() const;
};

long long TimeSpan::getTotalSeconds() const {
    return total_seconds;
}


/* МЕТОДЫ и ф
НЕ поддерживают: TimeSpan t = 1_h + t2 
    когда левый - литерал */ 
#if 1
TimeSpan operator - (const Time& t1, const Time& t2) {
    return TimeSpan(t1.getTotalSeconds() - t2.getTotalSeconds());
}

//функция
Time operator + (const Time t, const TimeSpan ts) {
    return Time(t.getTotalSeconds() + ts.getTotalSeconds());
}

Time operator - (const Time& t, const TimeSpan& ts) {
    return Time(t.getTotalSeconds() - ts.getTotalSeconds());
}

//функция
TimeSpan operator + (const TimeSpan ts1, const TimeSpan ts2) {
    return TimeSpan(ts1.getTotalSeconds() + ts2.getTotalSeconds());
}

TimeSpan operator - (const TimeSpan& ts1, const TimeSpan& ts2) {
    return TimeSpan(ts1.getTotalSeconds() - ts2.getTotalSeconds());
}
#endif 


/*НЕ МЕТОДЫ а свободные функции
*/ 
#if 0
TimeSpan operator - (const Time t1, const Time t2) {
    return TimeSpan(t1.getTotalSeconds() - t2.getTotalSeconds());
}

Time operator + (const Time t, const TimeSpan ts) {
    return Time(t.getTotalSeconds() + ts.getTotalSeconds());
}

Time operator - (const Time t, const TimeSpan ts) {
    return Time(t.getTotalSeconds() - ts.getTotalSeconds());
}

TimeSpan operator + (const TimeSpan ts1, const TimeSpan ts2) {
    return TimeSpan(ts1.getTotalSeconds() + ts2.getTotalSeconds());
}

TimeSpan operator - (const TimeSpan ts1, const TimeSpan ts2) {
    return TimeSpan(ts1.getTotalSeconds() - ts2.getTotalSeconds());
}
#endif


std::ostream& printTimeLike(std::ostream& out,
                            long long d, long long h,
                            long long m, long long s) {
    return out << d << "d "
               << h << "h "
               << m << "m "
               << s << "s"
               << "\n";
}

std::ostream& operator<<(std::ostream& out, const Time& t) {
    TimeParts tp = TimeCalc(t.getTotalSeconds());
    return printTimeLike(out, tp.d, tp.h, tp.m, tp.s);
}

std::ostream& operator<<(std::ostream& out, const TimeSpan& t) {
    TimeParts tp = TimeCalc(t.getTotalSeconds());
    return printTimeLike(out, tp.d, tp.h, tp.m, tp.s);
}


//Перегрузите операторы сравнения. Для С++20 достаточно определить оператор <=>.
std::strong_ordering operator<=>(const TimeSpan& ts1, const TimeSpan& ts2) {
    return ts1.getTotalSeconds() <=> ts2.getTotalSeconds();
}


//Реализуйте пользовательские литералы в пространестве имен <your_namespace>::literals: _d, _h, _m, _s.
namespace my_space::literals {

    TimeSpan operator"" _s(unsigned long long x) {
        return TimeSpan(x);
    }

    TimeSpan operator"" _m(unsigned long long x) {
        return TimeSpan(x* 60);
    }

    TimeSpan operator"" _h(unsigned long long x) {
        return TimeSpan(x * 3600);
    }

    TimeSpan operator"" _d(unsigned long long x) {
        return TimeSpan(x * 86400);
    }
}


using namespace my_space::literals;

int main() {
    TimeSpan ts0 = 1_h + 30_m + 90_s;
    std::cout << ts0;

    TimeSpan ts1 = 1_h - 30_m - 20_s;
    std::cout << ts1;

    Time t0(7200);
    //TimeSpan ts_sub (200);
    Time t1(-7200);
    std::cout << t1;

    Time sub = t0 - ts0; //2h - 1h_31m_30s
    std::cout << "Time operator - : " << sub << "\n";

    TimeSpan ts2 = 1_h + ts0; //!

    if (ts0 > ts1) {
        std::cout << ts0;
    } else {
        std::cout << ts1;
    }

    //Доп проверки:

    assert(ts0 > ts1);

    //
    if ((ts0 <=> ts1) == std::strong_ordering::greater) {
        std::cout << "First (ts0) greater than second (ts1): ";
        std::cout << ts1 << "\n";
    }

    return 0;
}