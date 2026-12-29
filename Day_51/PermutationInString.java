import java.util.Arrays;

public class PermutationInString {
    public static boolean checkInclusion(String s1, String s2) {
        int n1 = s1.length();
        int n2 = s2.length();
        if (n1 > n2) {
            return false;
        }

        int[] need = new int[26];
        int[] window = new int[26];

        // First window
        for (int i = 0; i < n1; i++) {
            need[s1.charAt(i) - 'a']++;
            window[s2.charAt(i) - 'a']++;
        }

        if (Arrays.equals(need, window)) {
            return true;
        }

        // Slide the window across the rest of s2
        for (int i = n1; i < n2; i++) {
            window[s2.charAt(i) - 'a']++;            // Add new right char
            window[s2.charAt(i - n1) - 'a']--;       // Remove old left char

            if (Arrays.equals(need, window)) {
                return true;
            }
        }

        return false;
    }

    public static void main(String[] args) {
        String s1 = "ab";
        String s2 = "eidbaooo";
        String s3 = "eidboaoo";

        System.out.println("Test 1 (" + s1 + ", " + s2 + "): " + checkInclusion(s1, s2)); // true
        System.out.println("Test 2 (" + s1 + ", " + s3 + "): " + checkInclusion(s1, s3)); // false
    }
}