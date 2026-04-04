#include <iostream>
#include <vector>
#include <format>
#include <compare>
#include <cassert>



struct TimeParts {
    long long d, h, m, s;
};

TimeParts TimeCalc(long long total) {
    TimeParts t;
    t.d = total / (24*3600);
    t.h = total / 3600 - t.d*24;
    t.m = total / 60 - t.h*60;
    t.s = total % 60;
    return t;
}


class Time {
    private:
    unsigned long long total_seconds;

    public:
    Time(long long t);
    Time(const TimeSpan& ts) {
        total_seconds = ts.getTotalSeconds();
    }
    //Rational& operator+=(Rational rhs);

    // unsigned long long getDays() const;
    // unsigned long long getHours() const;
    // unsigned long long getMinutes() const;
    // unsigned long long getSeconds() const;
    unsigned long long getTotalSeconds() const;
};

Time::Time(long long t) {
    total_seconds = t;
}

// Time(const TimeSpan& ts) {
//     totalSeconds = ts.getTotalSeconds();
// }

// Time operator+ (Time& lhs, Time& rhs) { //exlipt?
//     lhs += rhs;
//     return lhs;
// } 



    // unsigned long long Time::getDays() const {
    //     unsigned long long days = total_seconds / (24*3600);
    //     return days;
    // }

    // unsigned long long Time::getHours() const {

    //     unsigned long long hours = total_seconds / 3600 - getDays()*24;
    //     return hours;
    // }

    // unsigned long long Time::getMinutes() const {

    //     unsigned long long minutes = total_seconds / 60 - getHours()*60;
    //     return minutes;
    // }

    // unsigned long long Time::getSeconds() const { 
    //     unsigned long long seconds = total_seconds % 60; 
    //     return seconds;
    // }

    unsigned long long Time::getTotalSeconds() const {
        return total_seconds;
    }


class TimeSpan {
    private:
    std::vector<Time> duration;

    unsigned long long total_seconds;

    public:
    TimeSpan(unsigned long long s) {
        total_seconds = s;

    }

    unsigned long long getTotalSeconds() const;
};

unsigned long long TimeSpan::getTotalSeconds() const {
    return total_seconds;
}

// unsigned long long TimeSpan::getDays() const {
//     unsigned long long days = total_seconds / (24*3600);
//     return days;
// }

// unsigned long long TimeSpan::getHours() const {

//     unsigned long long hours = total_seconds / 3600 - getDays()*24;
//     return hours;
// }

// unsigned long long TimeSpan::getMinutes() const {

//     unsigned long long minutes = total_seconds / 60 - getHours()*60;
//     //minutes =- 60*(total_seconds / 360);
//     return minutes;
// }

// unsigned long long TimeSpan::getSeconds() const { 
//     unsigned long long seconds = total_seconds % 60; 
//     return seconds;
// }

/* МЕТОДЫ 
НЕ поддерживают: TimeSpan t = 1_h + t2 
    когда левый - литерал */ 
#if 0
TimeSpan operator - (const Time& t1, const Time& t2) {
    return TimeSpan(t1.getTotalSeconds() - t2.getTotalSeconds());
}

Time operator + (const Time& t, const TimeSpan& ts) {
    return Time(t.getTotalSeconds() - ts.getTotalSeconds());
}

Time operator - (const Time& t, const TimeSpan& ts) {
    return Time(t.getTotalSeconds() - ts.getTotalSeconds());
}

TimeSpan operator + (const TimeSpan& ts1, const TimeSpan& ts2) {
    return TimeSpan(ts1.getTotalSeconds() + ts2.getTotalSeconds());
}

TimeSpan operator - (const TimeSpan& ts1, const TimeSpan& ts2) {
    return TimeSpan(ts1.getTotalSeconds() - ts2.getTotalSeconds());
}
#endif 


/*НЕ МЕТОДЫ а свободные функции
*/ 
#if 1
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

/*
std::ostream& operator << (std::ostream& out, const Time& t) {
    std::cout << std::format("{:#02}d ", t.getDays());
    std::cout << std::format("{:#02}h ", t.getHours());
    std::cout << std::format("{:#02}m ", t.getMinutes());
    std::cout << std::format("{:#02}s ", t.getSeconds()) << "\n";
    return out;
}

//произошло дублирование
std::ostream& operator << (std::ostream& out, const TimeSpan& t) {
    std::cout << std::format("{:#02}d ", t.getDays());
    std::cout << std::format("{:#02}h ", t.getHours());
    std::cout << std::format("{:#02}m ", t.getMinutes());
    std::cout << std::format("{:#02}s ", t.getSeconds()) << "\n";
    return out;
}*/

//?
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
        //return printTimeLike(out, t.getDays(), t.getHours(), t.getMinutes(), t.getSeconds());
}


//Перегрузите операторы сравнения. Для С++20 достаточно определить оператор <=>.
std::strong_ordering operator<=>(const TimeSpan& ts1, const TimeSpan& ts2) {
    return ts1.getTotalSeconds() <=> ts2.getTotalSeconds();
}



// std::strong_ordering operator<=>(const TimeSpan& ts1, const TimeSpan& ts2) {
//     if (ts1.getTotalSeconds() < ts2.getTotalSeconds())
//         return std::strong_ordering::less;

//     if (ts1.getTotalSeconds() > ts2.getTotalSeconds())
//         return std::strong_ordering::greater;

//     return std::strong_ordering::equal;
// }

// bool operator==(const TimeSpan& ts1, const TimeSpan& ts2) {
//     return ts1.getTotalSeconds() == ts2.getTotalSeconds();
// }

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

    Time t0(3600);
    //TimeSpan ts_sub (200);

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

    //когда больше нуля когда меньше?
    if ((ts0 <=> ts1) == std::strong_ordering::less) {
        std::cout << "First less than second";
        std::cout << ts1 << "\n";
    }

    return 0;
}