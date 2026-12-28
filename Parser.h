// MatrixParser .h
#pragma once
#include "Matrix.h"
#include <string>

namespace MatrixParser {

    bool isSpaceChar(char c);
    bool isDigitChar(char c);
    std::string trim(const std::string& s);
    bool parseFloatStrict(const std::string& str, float& out);
    bool parseComplexToken(const std::string& rawToken, Complex& outVal);
    bool parseMatrix(const std::string& rawInput, Matrix& outMatrix);

}

// MatrixParser.cpp

namespace MatrixParser {

    bool isSpaceChar(char c) {
        return (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f');
    }

    bool isDigitChar(char c) {
        return (c >= '0' && c <= '9');
    }

    std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && isSpaceChar(s[start])) {
            ++start;
        }
        size_t end = s.size();
        while (end > start && isSpaceChar(s[end - 1])) {
            --end;
        }
        return s.substr(start, end - start);
    }

    bool parseFloatStrict(const std::string& str, float& out) {
        if (str.empty()) return false;

        size_t i = 0;
        size_t n = str.size();

        int sign = 1;
        if (str[i] == '+' || str[i] == '-') {
            if (str[i] == '-') sign = -1;
            ++i;
        }

        bool hasDigits = false;
        double value = 0.0;

        while (i < n && isDigitChar(str[i])) {
            hasDigits = true;
            value = value * 10.0 + static_cast<double>(str[i] - '0');
            ++i;
        }

        if (i < n && str[i] == '.') {
            ++i;
            double place = 0.1;
            while (i < n && isDigitChar(str[i])) {
                hasDigits = true;
                value += static_cast<double>(str[i] - '0') * place;
                place *= 0.1;
                ++i;
            }
        }

        if (!hasDigits) return false;

        int expTotal = 0;
        if (i < n && (str[i] == 'e' || str[i] == 'E')) {
            ++i;
            int expSign = 1;
            if (i < n && (str[i] == '+' || str[i] == '-')) {
                if (str[i] == '-') expSign = -1;
                ++i;
            }

            bool hasExpDigits = false;
            int expVal = 0;
            while (i < n && isDigitChar(str[i])) {
                hasExpDigits = true;
                expVal = expVal * 10 + (str[i] - '0');
                ++i;
            }
            if (!hasExpDigits) return false;
            expTotal = expSign * expVal;
        }

        if (i != n) return false;

        if (expTotal > 0) {
            for (int k = 0; k < expTotal; ++k) value *= 10.0;
        }
        else if (expTotal < 0) {
            for (int k = 0; k < -expTotal; ++k) value /= 10.0;
        }

        out = static_cast<float>(sign < 0 ? -value : value);
        return true;
    }

    bool parseComplexToken(const std::string& rawToken, Complex& outVal) {
        std::string tok = trim(rawToken);
        if (tok.empty()) return false;

        std::string compact;
        for (size_t i = 0; i < tok.size(); ++i) {
            if (!isSpaceChar(tok[i])) {
                compact.push_back(tok[i]);
            }
        }
        if (compact.empty()) return false;

        char last = compact[compact.size() - 1];
        if (last == 'i' || last == 'I' || last == 'j' || last == 'J') {
            std::string body = compact.substr(0, compact.size() - 1);
            if (body.empty() || body == "+") {
                outVal = Complex(0.0f, 1.0f);
                return true;
            }
            if (body == "-") {
                outVal = Complex(0.0f, -1.0f);
                return true;
            }

            int splitPos = -1;
            for (int i = static_cast<int>(body.size()) - 1; i > 0; --i) {
                char c = body[i];
                char prev = body[i - 1];
                if ((c == '+' || c == '-') && prev != 'e' && prev != 'E') {
                    splitPos = i;
                    break;
                }
            }

            if (splitPos == -1) {
                float imagVal = 0.0f;
                if (!parseFloatStrict(body, imagVal)) return false;
                outVal = Complex(0.0f, imagVal);
                return true;
            }
            else {
                std::string realPart = body.substr(0, splitPos);
                std::string imagPart = body.substr(splitPos);
                if (imagPart == "+") imagPart = "1";
                if (imagPart == "-") imagPart = "-1";
                float r = 0.0f, im = 0.0f;
                if (!parseFloatStrict(realPart, r) || !parseFloatStrict(imagPart, im)) return false;
                outVal = Complex(r, im);
                return true;
            }
        }

        float realVal = 0.0f;
        if (!parseFloatStrict(compact, realVal)) return false;
        outVal = Complex(realVal, 0.0f);
        return true;
    }

    bool parseMatrix(const std::string& rawInput, Matrix& outMatrix) {
        std::string s = trim(rawInput);
        if (s.size() < 3 || s[0] != '[' || s[s.size() - 1] != ']') {
            return false;
        }

        std::string inner = trim(s.substr(1, s.size() - 2));
        if (inner.empty()) return false;

        std::string rowStrings[MAX_SIZE];
        int rowCount = 0;
        size_t start = 0;

        while (true) {
            size_t pos = inner.find(';', start);
            std::string rowStr = (pos == std::string::npos)
                ? inner.substr(start)
                : inner.substr(start, pos - start);

            rowStr = trim(rowStr);
            if (rowStr.empty()) return false;
            if (rowCount >= MAX_SIZE) return false;

            rowStrings[rowCount++] = rowStr;
            if (pos == std::string::npos) break;
            start = pos + 1;
        }

        int expectedCols = -1;
        Matrix temp;
        if (!temp.setSize(rowCount, 1)) return false;

        for (int r = 0; r < rowCount; ++r) {
            const std::string& rowStr = rowStrings[r];
            std::string tokens[MAX_SIZE];
            int colCount = 0;

            size_t i = 0;
            while (i < rowStr.size()) {
                while (i < rowStr.size() && isSpaceChar(rowStr[i])) {
                    ++i;
                }
                if (i >= rowStr.size()) break;

                size_t j = i;
                while (j < rowStr.size() && !isSpaceChar(rowStr[j])) {
                    ++j;
                }

                if (colCount >= MAX_SIZE) return false;
                tokens[colCount++] = rowStr.substr(i, j - i);
                i = j;
            }

            if (colCount == 0) return false;
            if (expectedCols == -1) {
                expectedCols = colCount;
                if (!temp.setSize(rowCount, expectedCols)) return false;
            }
            else if (colCount != expectedCols) {
                return false;
            }

            for (int c = 0; c < colCount; ++c) {
                Complex val;
                if (!parseComplexToken(tokens[c], val)) return false;
                temp.setElement(r, c, val);
            }
        }

        outMatrix = temp;
        return true;
    }

} // namespace MatrixParser


