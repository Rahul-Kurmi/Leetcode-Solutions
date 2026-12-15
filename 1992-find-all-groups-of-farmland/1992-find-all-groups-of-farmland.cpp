class Solution {
public:
    vector<vector<int>> ans ;
    vector<vector<bool>> visited ;
    int startI , startJ ;

    void bfs(vector<vector<int>>& land , int i , int j ){
        int m = land.size() ;
        int n = land[0].size() ;

        if(visited[i][j] == 1) return ;

        visited[i][j] = true ;

        if(i+1 >= m && j+1 >= n){
            ans.push_back({startI , startJ , i , j});
            return ;
        }

        if(i+1 < m && j+1 < n && land[i+1][j] == 0 && land[i][j+1] == 0){
            ans.push_back({startI , startJ , i , j});
            return ;
        }

        if(j+1 >= n && i+1 < m && land[i+1][j] == 0){
            ans.push_back({startI , startJ , i , j});
            return ;
        }

        if(i+1 >= m && j+1 < n && land[i][j+1] == 0){
            ans.push_back({startI , startJ , i , j});
            return ;
        }


        // move as much down as possible 
        if(i+1 < m && land[i+1][j] == 1){
            bfs(land , i+1, j);
        }

        // move as much left as possible 
        if(j+1 < n && land[i][j+1] == 1){
            bfs(land , i , j+1);
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size() ;
        int n = land[0].size() ;

        visited.resize(m , vector<bool>(n , false)); 

        for(int i = 0 ; i < m ; i++){
            for(int j = 0 ; j < n ; j++){
                if(land[i][j] && !visited[i][j]){
                    startI = i ;
                    startJ = j ;

                    bfs(land, i , j);
                }
            }
        }

        return ans ;
    }
};