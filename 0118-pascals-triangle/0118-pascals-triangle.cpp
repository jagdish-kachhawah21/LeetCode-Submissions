class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        int rows = numRows;
        vector<vector<int>> ans(rows);

        int col = 1;
        for (int i = 0; i < rows; i++) {
            ans[i].resize(col);
            for (int j = 0; j < col; j++) {

                if (j == 0 || j == col - 1) {
                    ans[i][j] = 1;
                } else {
                    ans[i][j] = ans[i - 1][j - 1] + ans[i - 1][j];
                }
            }
            col++;
        }
        return ans;
    }
};