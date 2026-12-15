class Solution {
public:
    int m;
    int n;
    vector<vector<int>> result;
        
    vector<vector<int>> directions{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    void dfs(vector<vector<int>>& land, int i , int j , int& bottomRow , int& bottomCol){
        // mark as visited 
        land[i][j] = 0 ;

        // update 
        bottomRow = max(i, bottomRow);
        bottomCol = max(j, bottomCol);

        for(auto dir : directions){
            int i_ = i + dir[0];
            int j_ = j + dir[1];

            if(i_ >= 0 && j_ >= 0 && i_ < m && j_ < n && land[i_][j_] == 1){
                dfs(land, i_ , j_ , bottomRow, bottomCol);
            }
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();

        for(int i = 0 ; i < m ; i++){
            for(int j = 0 ; j < n ; j++){
                if(land[i][j] == 1){
                    int bottomRow = i;
                    int bottomCol = j;

                    dfs(land, i , j , bottomRow, bottomCol);
                    result.push_back({i, j , bottomRow, bottomCol});
                }
            }
        }

        return result ;
    }
};