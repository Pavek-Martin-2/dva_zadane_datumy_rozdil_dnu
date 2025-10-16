/*
rozdil dva datumu, pocet dnu mezi, vcetne osetreni vstupu <regex>
toto cele navrhl Microsoft copilot IA viz screenshoty
7 importovanych knihoven, kdyz teda pominu <regex> tak 6
*/

#include <iostream>
#include <string>
#include <sstream>
#include <regex>
#include <cstdint>
#include <cstdlib>
#include <cmath>

using namespace std;

using int64 = long long;

// Vrací pocet dnu od 1970-01-01 pro zadané gregoriánské datum
// Algoritmus prevzatý z Howard Hinnant days_from_civil
int64 days_from_civil(int y, unsigned m, unsigned d) {
    y -= m <= 2;
    const int64 era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);          // [0, 399]
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1; // [0, 365]
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;         // [0, 146096]
    return era * 146097 + static_cast<int64>(doe) - 719468;
}

// Pokusí se rozparsovat retezec do (y,m,d). Vrací true pokud uspelo.
bool parse_date(const string &s, int &y, unsigned &m, unsigned &d) {
    smatch mtx;
    // yyyy-MM-dd
    static const regex re_iso(R"(^\s*(\d{4})-(\d{1,2})-(\d{1,2})\s*$)");
    if (regex_match(s, mtx, re_iso)) {
        y = stoi(mtx[1].str());
        m = static_cast<unsigned>(stoi(mtx[2].str()));
        d = static_cast<unsigned>(stoi(mtx[3].str()));
        return true;
    }
    // dd.MM.yyyy nebo d.M.yyyy
    static const regex re_cz(R"(^\s*(\d{1,2})\.(\d{1,2})\.(\d{4})\s*$)");
    if (regex_match(s, mtx, re_cz)) {
        d = static_cast<unsigned>(stoi(mtx[1].str()));
        m = static_cast<unsigned>(stoi(mtx[2].str()));
        y = stoi(mtx[3].str());
        return true;
    }
    // M/d/yyyy nebo MM/dd/yyyy (americký)
    static const regex re_us(R"(^\s*(\d{1,2})/(\d{1,2})/(\d{4})\s*$)");
    if (regex_match(s, mtx, re_us)) {
        m = static_cast<unsigned>(stoi(mtx[1].str()));
        d = static_cast<unsigned>(stoi(mtx[2].str()));
        y = stoi(mtx[3].str());
        return true;
    }
    // fallback: pokusíme se o jednoduché rozdelení podle necíselných znaku
    {
        string tmp;
        for (char c : s) tmp += (isdigit(static_cast<unsigned char>(c)) ? c : ' ');
        istringstream iss(tmp);
        int a, b, c2;
        if (iss >> a >> b >> c2) {
            // heuristika: pokud první císlo má 4 cifry => yyyy mm dd
            if (a >= 1000) { y = a; m = static_cast<unsigned>(b); d = static_cast<unsigned>(c2); return true; }
            // pokud tretí císlo má 4 cifry => dd mm yyyy nebo mm dd yyyy
            if (c2 >= 1000) {
                // tip: casteji používáme dd.mm.yyyy v CZ -> interpretujme jako d m yyyy
                d = static_cast<unsigned>(a);
                m = static_cast<unsigned>(b);
                y = c2;
                return true;
            }
        }
    }
    return false;
}

bool valid_date(int y, unsigned m, unsigned d) {
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;
    static const unsigned mdays[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    unsigned maxd = mdays[m];
    // prestupný rok
    bool leap = ( (y % 4 == 0) && (y % 100 != 0) ) || (y % 400 == 0);
    if (m == 2 && leap) maxd = 29;
    return d <= maxd;
}

int main() {
    string s1, s2;
    cout << "Zadejte prvni datum (napr. 2025-10-15 nebo 15.10.2025): ";
    if (!getline(cin, s1)) return 1;
    cout << "Zadejte druhe datum (napr. 2025-10-20 nebo 20.10.2025): ";
    if (!getline(cin, s2)) return 1;

    int y1=0, y2=0;
    unsigned m1=0, d1=0, m2=0, d2=0;
    if (!parse_date(s1, y1, m1, d1)) {
        cerr << "Nelze rozpoznat prve datum: " << s1 << "\n";
        return 1;
    }
    if (!parse_date(s2, y2, m2, d2)) {
        cerr << "Nelze rozpoznat druhe datum: " << s2 << "\n";
        return 1;
    }
    if (!valid_date(y1,m1,d1)) {
        cerr << "Prvni datum neni platne: " << s1 << "\n";
        return 1;
    }
    if (!valid_date(y2,m2,d2)) {
        cerr << "Druhe datum neni platne: " << s2 << "\n";
        return 1;
    }

    int64 days1 = days_from_civil(y1, m1, d1);
    int64 days2 = days_from_civil(y2, m2, d2);
    int64 diff = llabs(days2 - days1);

    cout << "Prvni datum  : " << y1 << "-" << (m1 < 10 ? "0" : "") << m1 << "-" << (d1 < 10 ? "0" : "") << d1 << "\n";
    cout << "Druhe datum  : " << y2 << "-" << (m2 < 10 ? "0" : "") << m2 << "-" << (d2 < 10 ? "0" : "") << d2 << "\n";
    cout << "Pocet dnu mezi daty: " << diff << "\n";
    system("pause");
    return 0;
}


