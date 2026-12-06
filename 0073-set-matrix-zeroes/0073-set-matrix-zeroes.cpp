class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        int lowest = INT_MAX-3;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (matrix[i][j] == 0) {
                    matrix[i][j] = lowest;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (matrix[i][j] == lowest) {
                    for (int a = 0; a < n; a++) {
                        if (matrix[a][j] == lowest && a != i) {
                            continue;
                        }
                        matrix[a][j] = 0;
                    }
                    for (int a = 0; a < m; a++) {
                        if (matrix[i][a] == lowest && a != j) {
                            continue;
                        }
                        matrix[i][a] = 0;
                    }
                }
            }
        }
    }
};