#include <stdio.h>
#include <string.h>

int lengthOfLongestSubstring(const char *s) {
    int last[256];
    for (int i = 0; i < 256; i++) {
        last[i] = -1;
    }

    int left = 0;
    int maxLen = 0;
    int n = strlen(s);

    for (int right = 0; right < n; right++) {
        unsigned char c = (unsigned char)s[right];
        if (last[c] >= left) {
            left = last[c] + 1;
        }
        last[c] = right;
        int len = right - left + 1;
        if (len > maxLen) {
            maxLen = len;
        }
    }

    return maxLen;
}

int main() {
    const char *tests[] = {"abcabcbb", "bbbbb", "pwwkew", ""};
    int count = 4;

    for (int i = 0; i < count; i++) {
        printf("\"%s\" -> %d\n", tests[i], lengthOfLongestSubstring(tests[i]));
    }

    return 0;
}