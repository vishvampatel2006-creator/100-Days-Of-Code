import java.util.HashMap;
import java.util.Map;

public class LongestUniqueSubstring {
    public int lengthOfLongestSubstring(String s) {
        if (s == null || s.isEmpty()) {
            return 0;
        }

        Map<Character, Integer> lastSeen = new HashMap<>();
        int left = 0;
        int best = 0;

        for (int right = 0; right < s.length(); right++) {
            char ch = s.charAt(right);
            if (lastSeen.containsKey(ch) && lastSeen.get(ch) >= left) {
                left = lastSeen.get(ch) + 1;
            }
            lastSeen.put(ch, right);
            best = Math.max(best, right - left + 1);
        }

        return best;
    }

    public static void main(String[] args) {
        LongestUniqueSubstring solver = new LongestUniqueSubstring();
        System.out.println(solver.lengthOfLongestSubstring("abcabcbb")); // 3
        System.out.println(solver.lengthOfLongestSubstring("bbbbb"));    // 1
        System.out.println(solver.lengthOfLongestSubstring("pwwkew"));   // 3
        System.out.println(solver.lengthOfLongestSubstring(""));         // 0
    }
}
