
/*
===========================================================
Problem: String to Integer (atoi)
LeetCode: 8
Difficulty: Medium

Description:
Implement the atoi function that converts a string into a
32-bit signed integer.

The conversion process:
1. Ignore leading whitespace.
2. Determine the sign.
3. Read consecutive digits.
4. Stop at the first non-digit character.
5. Clamp the result to the 32-bit signed integer range.

Example:
Input:
s = "   -42"

Output:
-42

Approach:
Use string traversal and a long long variable to build
the integer digit by digit.

1. Skip leading spaces.
2. Determine whether the number is positive or negative.
3. Convert consecutive digits.
4. Check overflow before multiplying by 10 and adding
   the next digit.
5. Return INT_MAX or INT_MIN if the limit is exceeded.

Time Complexity: O(n)
Space Complexity: O(1)
===========================================================
*/
#include <string>
#include <climits>
#include <iostream>
#include <cctype>
using namespace std;

class Solution {
public:
    int myAtoi(string s) {
        int i = 0;
        int n = s.length();

        // Skip leading spaces
        while (i < n && s[i] == ' ') {
            i++;
        }

        // Determine sign
        int sign = 1;

        if (i < n && s[i] == '-') {
            sign = -1;
            i++;
        }
        else if (i < n && s[i] == '+') {
            i++;
        }

        long long result = 0;

        // Convert consecutive digits
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            int digit = s[i] - '0';

            // Check overflow before updating result
            if (sign == 1 &&
                result > (INT_MAX - digit) / 10) {
                return INT_MAX;
            }

            if (sign == -1 &&
                result > (2147483648LL - digit) / 10) {
                return INT_MIN;
            }

            result = result * 10 + digit;
            i++;
        }

        return static_cast<int>(result * sign);
    }
};
