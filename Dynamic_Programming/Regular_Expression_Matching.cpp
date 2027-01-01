
/*
===========================================================
Problem: Regular Expression Matching
LeetCode: 10
Difficulty: Hard

Description:
Given a string s and a pattern p, implement regular
expression matching with support for:

1. '.' Matches any single character.
2. '*' Matches zero or more occurrences of the
   preceding character.

The match must cover the entire input string.

Example:
Input:
s = "aa"
p = "a*"

Output:
true

Explanation:
'a*' can match "aa" by repeating 'a' twice.

Approach:
Use 2D Dynamic Programming.

dp[i][j] represents whether the first i characters of s
match the first j characters of p.

1. Initialize dp[0][0] = true.
2. Handle patterns that can match an empty string,
   such as a*, a*b*, etc.
3. If characters match or pattern contains '.',
   use dp[i-1][j-1].
4. If pattern contains '*':
   - Zero occurrences: dp[i][j-2]
   - One or more occurrences:
     dp[i-1][j], if the preceding character matches.
5. Return dp[m][n].

Time Complexity: O(m * n)
Space Complexity: O(m * n)

===========================================================
*/
#include <string>
#include <vector>
#include <iostream>
using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.size();
        int n = p.size();

        vector<vector<bool>> dp(
            m + 1, vector<bool>(n + 1, false)
        );

        // Empty string matches empty pattern
        dp[0][0] = true;

        // Handle patterns like a*, a*b*, etc.
        for (int j = 2; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 2];
            }
        }

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {

                // Characters match or pattern has '.'
                if (p[j - 1] == '.' ||
                    s[i - 1] == p[j - 1]) {

                    dp[i][j] = dp[i - 1][j - 1];
                }

                // Pattern contains '*'
                else if (p[j - 1] == '*') {

                    // Case 1: Zero occurrences
                    dp[i][j] = dp[i][j - 2];

                    // Case 2: One or more occurrences
                    if (p[j - 2] == '.' ||
                        p[j - 2] == s[i - 1]) {

                        dp[i][j] =
                            dp[i][j] || dp[i - 1][j];
                    }
                }
            }
        }

        return dp[m][n];
    }
};
