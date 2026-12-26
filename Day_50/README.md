# Day 50 - Longest Substring Without Repeating Characters
- **Language:** Java (OOP, HashMap sliding window)
- **Complexity:** Time O(n) | Space O(min(n, charset))
- **Key rule:** Only jump `left` forward when `lastSeen.get(ch) >= left` so stale indices never pull `left` backward.
