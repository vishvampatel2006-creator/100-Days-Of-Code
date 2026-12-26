import java.util.HashMap;
import java.util.Map;

public class FrequencyWindowTracker {
    private final Map<Integer, Integer> counts = new HashMap<>();

    public int longestSubarrayWithAtMostKDistinct(int[] nums, int k) {
        if (nums == null || nums.length == 0 || k <= 0) {
            return 0;
        }

        counts.clear();
        int left = 0;
        int best = 0;

        for (int right = 0; right < nums.length; right++) {
            counts.put(nums[right], counts.getOrDefault(nums[right], 0) + 1);

            while (counts.size() > k) {
                int leftVal = nums[left];
                int nextCount = counts.get(leftVal) - 1;
                if (nextCount == 0) {
                    counts.remove(leftVal);
                } else {
                    counts.put(leftVal, nextCount);
                }
                left++;
            }

            best = Math.max(best, right - left + 1);
        }

        return best;
    }

    public static void main(String[] args) {
        FrequencyWindowTracker tracker = new FrequencyWindowTracker();
        int[] sample = {1, 2, 1, 2, 3};
        System.out.println(tracker.longestSubarrayWithAtMostKDistinct(sample, 2)); // 4
    }
}
