#include <iostream>
#include <string>
using namespace std;

class Solution {
  public:
    string RemoveParanthesis(string& s) {
        int count = 0;
        int write = 0;
        for (int i = 0; i < s.size(); i++) {
            if (s[i] == '(') {
                if (count > 0) {
                    s[write++] = s[i];
                }
                count++;
            } else {
                count--;
                if (count > 0) {
                    s[write++] = s[i];
                }
            }
        }
        s.resize(write);
        return s;
    }

    // below one takes outerspace o(n) and auxilary 0(1)
    string RemovePr(string& s) {
        int count = 0;
        string ans = "";
        for (int i = 0; i < s.size(); i++) {
            if (s[i] == '(') {
                if (count > 0) {
                    ans += s[i];
                }
                count++;
            } else {
                count--;
                if (count > 0) {
                    ans += s[i];
                }
            }
        }
        return ans;
    }
};

int main() {
    Solution sol;

    string s1 = "(()())(())";
    string s2 = "(()())(())";

    cout << sol.RemoveParanthesis(s1) << "\n";
    cout << sol.RemovePr(s2) << "\n";

    return 0;
}