class Solution {
public:
    int countInvertedPyramids(vector<vector<int>> grid){
        int rows = grid.size();
        int cols = grid[0].size();

        int count = 0 ;

        for(int i = 1 ; i < rows ; i++){
            for(int j = 1 ; j < cols - 1 ; j++){
                // we have to check maxLeftPyramid rightMaxPyramid
                // also if cuurent is 1 we have to check for just above also to be 1
                if(grid[i][j] && grid[i-1][j]){ 
                    grid[i][j] = min(grid[i-1][j-1] , grid[i-1][j+1]) + 1;
                    count += grid[i][j] - 1 ; // total pyramids = pyramidHeight - 1   
                }
            }
        }

        return count ;
    }

    int countPyramids(vector<vector<int>>& grid) {

        // this will calculate all the inverted pyramids
        int result = countInvertedPyramids(grid);

        // reverse current to calculate all the pyramids count
        reverse(grid.begin() , grid.end());

        result += countInvertedPyramids(grid);

        return result ;
    }
};