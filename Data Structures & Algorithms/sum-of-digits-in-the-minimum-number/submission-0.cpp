class Solution {
public:
    int sumOfDigits(vector<int>& nums) {
        int min = *min_element(nums.begin(), nums.end());

        int val = 0;
        while(min > 0){
            val += min % 10;
            min /= 10;
        }

        return val % 2 != 1;
    }
};
