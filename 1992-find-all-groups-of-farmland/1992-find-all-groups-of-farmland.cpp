class Solution {
public:
    int m;
    int n;
    vector<vector<int>> result;
        
    vector<vector<int>> directions{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    void bfs(vector<vector<int>>& land, int i , int j , int& bottomRow , int& bottomCol){
        queue<pair<int , int>> que ;
        que.push({i, j});
        land[i][j] = 0 ; // mark visited 

        while(!que.empty()){
            auto pair = que.front();
            que.pop();

            bottomRow = max(bottomRow, pair.first);
            bottomCol = max(bottomCol, pair.second);

            for(auto dir : directions){
                int _i = pair.first + dir[0];
                int _j = pair.second + dir[1];

                if(_i >= 0 && _j >= 0 && _i < m && _j < n && land[_i][_j] == 1){
                    land[_i][_j] = 0 ; // mark as visited
                    que.push({_i, _j});
                }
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

                    bfs(land, i , j , bottomRow, bottomCol);
                    result.push_back({i, j , bottomRow, bottomCol});
                }
            }
        }

        return result ;
    }
};