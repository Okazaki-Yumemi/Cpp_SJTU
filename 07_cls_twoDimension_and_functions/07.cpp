
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

const int WIDTH = 28;
const int GAP = 4;

bool leap(int y) {
    return y % 400 == 0 ||
           (y % 4 == 0 && y % 100 != 0);
}

int monthDays(int y, int m) {
    const int days[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    return days[m - 1] + (m == 2 && leap(y));
}

// 输出居中的月份标题
void printTitle(int m) {
    string name = to_string(m) + "月";

    // 一个汉字按两个显示列计算
    int visibleWidth = (int)to_string(m).size() + 2;

    int L = (WIDTH - visibleWidth) / 2;
    int R = WIDTH - visibleWidth - L;

    cout << string(L, ' ')
         << name
         << string(R, ' ');
}

// 输出一个月的其中一周
void printWeek(int first, int days, int week) {
    for (int w = 0; w < 7; w++) {
        int date = week * 7 + w - first + 1;

        if (date >= 1 && date <= days) {
            cout << left << setw(4) << date;
        } else {
            cout << "    ";
        }
    }
}

int main() {
    int year;
    cin >> year;

    int first[13] = {};
    int days[13] = {};

    // 1900 年 1 月 1 日是星期一
    // 星期日 = 0
    int weekday = 1;

    for (int y = 1900; y < year; y++) {
        weekday = (weekday + 365 + leap(y)) % 7;
    }

    for (int m = 1; m <= 12; m++) {
        first[m] = weekday;
        days[m] = monthDays(year, m);
        weekday = (weekday + days[m]) % 7;
    }

    cout << year << "年的日历:" << "\n\n";

    for (int quarter = 0; quarter < 4; quarter++) {
        int start = quarter * 3 + 1;

        // 三个月份标题
        for (int j = 0; j < 3; j++) {
            printTitle(start + j);
            if (j < 2) cout << string(GAP, ' ');
        }
        cout << '\n';

        // 星期标题
        for (int j = 0; j < 3; j++) {
            cout << "Sun Mon Tue Wed Thu Fri Sat ";
            if (j < 2) cout << string(GAP, ' ');
        }
        cout << '\n';

        // 计算本季度最多需要几行日期
        int maxWeeks = 0;
        for (int j = 0; j < 3; j++) {
            int m = start + j;
            int weeks = (first[m] + days[m] + 6) / 7;
            maxWeeks = max(maxWeeks, weeks);
        }

        // 同时输出三个月的每一周
        for (int week = 0; week < maxWeeks; week++) {
            for (int j = 0; j < 3; j++) {
                int m = start + j;

                printWeek(first[m], days[m], week);

                if (j < 2) {
                    cout << string(GAP, ' ');
                }
            }
            cout << '\n';
        }

        // 季度之间空一行
        if (quarter < 3) {
            cout << '\n';
        }
    }

    // 末尾额外空两行
    cout << "\n\n";

    return 0;
}
