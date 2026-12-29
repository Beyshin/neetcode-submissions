class Solution {
public:
    vector<string> generatePossibleNextMoves(string currentState){
        vector<string> ans;
        int n = currentState.size();
        for(int i = 0; i<n-1; i++){
            bool flag = currentState[i+1] == '+' && currentState[i] == '+';
            if(flag){
                currentState[i] = currentState[i+1] = '-';
                ans.push_back(currentState);
                currentState[i] = currentState[i+1] = '+';
            }
        }

        return ans;
    }
};
