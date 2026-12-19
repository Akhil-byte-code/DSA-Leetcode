class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;                       // position in s
        int n = s.size();

        for (const string& w : words) {
            // Word would overflow s, or doesn't match the next chunk of s
            if (i + w.size() > n || s.compare(i, w.size(), w) != 0)
                return false;

            i += w.size();
            if (i == n) return true;     // s fully built from first k words
        }
        return false;                    // ran out of words before covering s
    }
};
