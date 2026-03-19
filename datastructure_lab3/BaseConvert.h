#pragma once
#include <string>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <cmath>

namespace bc {

    inline int ctv(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
        if (c >= 'a' && c <= 'z') return c - 'a' + 10;
        throw std::invalid_argument(std::string("bad char: ") + c);
    }

    inline char vtc(int v) {
        return v < 10 ? '0' + v : 'A' + v - 10;
    }

    inline std::string fmt(double val) {
        bool neg = (val < 0.0) || (val == 0.0 && std::signbit(val));
        double ab = std::abs(val);
        double sc = ab * 1000.0;
        long long tr = (long long)sc;
        double fr = sc - tr;
        long long ms;
        if (std::abs(fr - 0.5) < 1e-9)
            ms = (tr % 2 == 0) ? tr : tr + 1;
        else
            ms = (long long)std::round(sc);
        long long ip = ms / 1000;
        long long fp = ms % 1000;
        std::string si;
        if (ip == 0) si = "0";
        else { long long t = ip; while (t > 0) { si += ('0' + t % 10); t /= 10; } std::reverse(si.begin(), si.end()); }
        int d[3] = { (int)(fp/100), (int)(fp/10%10), (int)(fp%10) };
        int k = 3;
        while (k > 1 && d[k-1] == 0) k--;
        std::string sf;
        for (int i = 0; i < k; i++) sf += ('0' + d[i]);
        return (neg ? "-" : "") + si + "." + sf;
    }

    struct Num {
        bool neg = false;
        std::string ip, fp, rp;
        bool hasR = false;
    };

    inline Num parse(const std::string& s) {
        Num n;
        int i = 0, sz = (int)s.size();
        if (i < sz && (s[i] == '+' || s[i] == '-')) { if (s[i] == '-') n.neg = true; i++; }
        while (i < sz && s[i] != '.' && s[i] != '(') n.ip += s[i++];
        if (i < sz && s[i] == '.') { i++; while (i < sz && s[i] != '(') n.fp += s[i++]; }
        if (i < sz && s[i] == '(') {
            i++;
            while (i < sz && s[i] != ')') n.rp += s[i++];
            if (i >= sz) throw std::invalid_argument("unclosed paren");
            i++;
            n.hasR = true;
        }
        if (i < sz) throw std::invalid_argument("trailing chars");
        if (n.ip.empty() && n.fp.empty() && n.rp.empty()) throw std::invalid_argument("empty");
        return n;
    }

    inline double toD(const std::string& raw, int base) {
        if (base < 2 || base > 16) throw std::invalid_argument("base out of range");
        for (unsigned char c : raw) if (c > 127) throw std::invalid_argument("non-ascii");
        std::string s = raw;
        { int l = 0, r = (int)s.size()-1; while (l<=r && (s[l]==' '||s[l]=='\t')) l++; while (r>=l && (s[r]==' '||s[r]=='\t')) r--; s = s.substr(l, r-l+1); }
        for (char c : s) if (c == ' ' || c == '\t') throw std::invalid_argument("space in number");
        Num n = parse(s);
        auto chk = [&](const std::string& p) { for (char c : p) { int v = ctv(c); if (v >= base) throw std::invalid_argument("digit out of range"); } };
        chk(n.ip); chk(n.fp); if (n.hasR) chk(n.rp);
        double res = 0.0;
        for (char c : n.ip) { res = res * base + ctv(c); if (res > 999999.0) throw std::invalid_argument("too large"); }
        double f = 1.0 / base;
        for (char c : n.fp) { res += ctv(c) * f; f /= base; }
        if (n.hasR && !n.rp.empty()) {
            int len = (int)n.rp.size();
            double rv = 0.0;
            for (char c : n.rp) rv = rv * base + ctv(c);
            double bp = std::pow(base, len);
            res += f * rv / std::pow(base, len-1) / (1.0 - 1.0/bp);
        }
        return n.neg ? -res : res;
    }

    inline std::string fromD(double v, int) { return fmt(v); }

    inline double op(double a, char o, double b) {
        if (o == '+') return a + b;
        if (o == '-') return a - b;
        if (o == '*') return a * b;
        if (o == '/') { if (std::abs(b) < 1e-15) throw std::runtime_error("div by zero"); return a / b; }
        if (o == '^') return std::pow(a, b);
        throw std::invalid_argument("Invalid operator");
    }

    inline int prec(char o) {
        if (o == '+' || o == '-') return 1;
        if (o == '*' || o == '/') return 2;
        if (o == '^') return 3;
        return 0;
    }

    inline double eval(const std::string& expr, int base) {
        std::vector<double> ns;
        std::vector<char> os;
        std::string c1;
        bool nnn = true;
        bool inR = false;

        auto app = [&]() {
            if (ns.size() < 2 || os.empty()) throw std::runtime_error("bad expr");
            double b = ns.back(); ns.pop_back();
            double a = ns.back(); ns.pop_back();
            char o = os.back(); os.pop_back();
            ns.push_back(op(a, o, b));
        };
        auto push = [&]() { if (!c1.empty()) { ns.push_back(toD(c1, base)); c1.clear(); } };
        auto isNum = [&]() -> bool {
            if (c1.empty()) return false;
            char l = c1.back();
            return l == '.' || (l>='0'&&l<='9') || (l>='a'&&l<='z') || (l>='A'&&l<='Z');
        };

        int n = (int)expr.size();
        for (int i = 0; i < n; i++) {
            char c = expr[i];
            if (c == ' ' || c == '\t') continue;
            if (inR) { c1 += c; if (c == ')') inR = false; continue; }
            if (c == '(') {
                if (isNum()) { c1 += c; inR = true; }
                else { push(); os.push_back('('); nnn = true; }
                continue;
            }
            if (c == ')') {
                push();
                while (!os.empty() && os.back() != '(') app();
                if (os.empty()) throw std::runtime_error("mismatched paren");
                os.pop_back(); nnn = false; continue;
            }
            if ((c == '+' || c == '-') && nnn) { c1 += c; nnn = false; continue; }
            if (c == '*' && i+1 < n && expr[i+1] == '*') {
                push();
                while (!os.empty() && os.back() != '(' && prec(os.back()) >= 3) app();
                os.push_back('^'); i++; nnn = true; continue;
            }
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                push();
                while (!os.empty() && os.back() != '(' && prec(os.back()) >= prec(c)) app();
                os.push_back(c); nnn = true; continue;
            }
            c1 += c; nnn = false;
        }
        if (inR) throw std::invalid_argument("unclosed recur in expr");
        push();
        while (!os.empty()) { if (os.back() == '(') throw std::runtime_error("mismatched paren"); app(); }
        if (ns.size() != 1) throw std::runtime_error("bad expr result");
        return ns[0];
    }

}