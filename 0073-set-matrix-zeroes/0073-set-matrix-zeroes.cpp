class Solution {
public:
    // ANOTHER BRUTE FORCE SOLUTION

    // void markRow(vector<vector<int>>& matrix, int r, int m) {
    //     for (int j = 0; j < m; j++) {
    //         if (matrix[r][j] != 0) {
    //             matrix[r][j] = -1;
    //         }
    //     }
    // }

    // void markCol(vector<vector<int>>& matrix, int c, int n) {
    //     for (int i = 0; i < n; i++) {
    //         if (matrix[i][c] != 0) {
    //             matrix[i][c] = -1;
    //         }
    //     }
    // }
    void setZeroes(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();

        vector<int> markCol(m, 0);
        vector<int> markRow(n, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (matrix[i][j] == 0) {
                    markCol[j] = 1;
                    markRow[i] = 1;
                }
            }
        }

        for (int j = 0; j < m; j++) {
            if (markCol[j] == 1) {

                for (int k = 0; k < n; k++) {
                    matrix[k][j] = 0;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            if (markRow[i] == 1) {

                for (int k = 0; k < m; k++) {
                    matrix[i][k] = 0;
                }
            }
        }

        // ANOTHER BRUTE FORCE SOLUTION
        // int n = matrix.size();
        // int m = matrix[0].size();

        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < m; j++) {
        //         if (matrix[i][j] == 0) {
        //             markRow(matrix, i, m);
        //             markCol(matrix, j, n);
        //         }
        //     }
        // }

        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < m; j++) {
        //         if (matrix[i][j] == -1) {
        //             matrix[i][j] = 0;
        //         }
        //     }
        // }

        // MY SOLUTION
        // int n = matrix.size();
        // int m = matrix[0].size();
        // int lowest = INT_MAX-3;
        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < m; j++) {
        //         if (matrix[i][j] == 0) {
        //             matrix[i][j] = lowest;
        //         }
        //     }
        // }

        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < m; j++) {
        //         if (matrix[i][j] == lowest) {
        //             for (int a = 0; a < n; a++) {
        //                 if (matrix[a][j] == lowest && a != i) {
        //                     continue;
        //                 }
        //                 matrix[a][j] = 0;
        //             }
        //             for (int a = 0; a < m; a++) {
        //                 if (matrix[i][a] == lowest && a != j) {
        //                     continue;
        //                 }
        //                 matrix[i][a] = 0;
        //             }
        //         }
        //     }
        // }
    }
};