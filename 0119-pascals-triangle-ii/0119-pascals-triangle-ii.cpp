class Solution {
public:
    vector<int> getRow(int rowIndex) {

        vector<vector<int>> ans(rowIndex+1);

        int col = 1;
        for (int i = 0; i < rowIndex+1; i++) {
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
        return ans[rowIndex];
    }
};