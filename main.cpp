#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class Date
{
private:
	int _year;
	int _month;
	int _day;

    bool isLeapYear(int year) const {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int getMonthDays(int year, int month) const {
        if (month == 2 && isLeapYear(year)) return 29;
        return month_days[month];
    }

    bool isValid(int year, int month, int day) const {
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > getMonthDays(year, month)) return false;
        return true;
    }

public:
    Date() : _year(1900), _month(1), _day(1) {}

    Date(int yy, int mm, int dd) {
        if (isValid(yy, mm, dd)) {
            _year = yy;
            _month = mm;
            _day = dd;
        } else {
            _year = 1900;
            _month = 1;
            _day = 1;
        }
    }

    Date& operator++() {
        _day++;
        if (_day > getMonthDays(_year, _month)) {
            _day = 1;
            _month++;
            if (_month > 12) {
                _month = 1;
                _year++;
            }
        }
        return *this;
    }

    Date operator++(int) {
        Date temp = *this;
        ++(*this);
        return temp;
    }

    Date& operator--() {
        _day--;
        if (_day < 1) {
            _month--;
            if (_month < 1) {
                _month = 12;
                _year--;
            }
            _day = getMonthDays(_year, _month);
        }
        return *this;
    }

    Date operator--(int) {
        Date temp = *this;
        --(*this);
        return temp;
    }

    Date operator+(int days) const {
        Date res = *this;
        if (days < 0) return res - (-days);
        while (days > 0) {
            int remain = getMonthDays(res._year, res._month) - res._day;
            if (days <= remain) {
                res._day += days;
                days = 0;
            } else {
                days -= (remain + 1);
                res._day = 1;
                res._month++;
                if (res._month > 12) {
                    res._month = 1;
                    res._year++;
                }
            }
        }
        return res;
    }

    Date operator-(int days) const {
        Date res = *this;
        if (days < 0) return res + (-days);
        while (days > 0) {
            if (days < res._day) {
                res._day -= days;
                days = 0;
            } else {
                days -= res._day;
                res._month--;
                if (res._month < 1) {
                    res._month = 12;
                    res._year--;
                }
                res._day = getMonthDays(res._year, res._month);
            }
        }
        return res;
    }

    bool operator<(const Date& other) const {
        if (_year != other._year) return _year < other._year;
        if (_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    int toDays() const {
        int y = _year;
        int m = _month;
        int d = _day;
        if (m <= 2) {
            y--;
            m += 12;
        }
        return 365 * y + y / 4 - y / 100 + y / 400 + 153 * (m + 1) / 5 + d - 306;
    }

    int operator-(const Date& other) const {
        int days1 = this->toDays();
        int days2 = other.toDays();
        return days1 > days2 ? days1 - days2 : days2 - days1;
    }

    friend ostream& operator<<(ostream& os, const Date& d) {
        os << d._year << "-" << d._month << "-" << d._day;
        return os;
    }
};

void Test()
{
    int op;
    cin >> op;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
        cout << d0 << endl;
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << endl;
        // (d0+100).out();
        cout << d0 - 1000 << endl;
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << endl;
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << d0 - d1 << endl;
    }
}

int main()
{
	Test();
	return 0;
}
