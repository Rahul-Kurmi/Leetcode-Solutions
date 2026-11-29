class Solution {
public:
    int findParentDSU(int x , vector<int>& parent){
        if(x == parent[x]) return x ;

        return parent[x] = findParentDSU(parent[x] , parent);
    }

    void UnionDSU(int x , int y , vector<int>& parent , vector<int>& rank){
        if(x == y) return ;

        int xParent = findParentDSU(x, parent);
        int yParent = findParentDSU(y, parent);

        if(xParent == yParent) return ;

        if(rank[xParent] > rank[yParent]){
            parent[yParent] = xParent;
        }
        else if(rank[yParent] > rank[xParent]){
            parent[xParent] = yParent; 
        }
        else{ // when rank is same
            parent[xParent] = yParent; 
            rank[xParent]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int>  rank(n , 0);
        vector<int> parent(n);
        for(int i = 0 ; i < n ; i++){
            parent[i] = i ;
        }

        vector<bool> ans ;

        for(auto request : requests){
            int parentReqX = findParentDSU(request[0] , parent);
            int parentReqY = findParentDSU(request[1] , parent);

            bool canBeFriends = true ;
            for(auto restriction : restrictions){
                int parentResX = findParentDSU(restriction[0] , parent);
                int parentResY = findParentDSU(restriction[1] , parent);

                if(((parentReqX == parentResX) && (parentReqY == parentResY)) || 
                    ((parentReqY == parentResX) && (parentReqX == parentResY))){
                    canBeFriends = false ;
                    break ;
                }
            }

            if(canBeFriends){ // perform Union Operation if they can be friends
                UnionDSU(request[0], request[1], parent, rank);
            }

            ans.push_back(canBeFriends);
        }

        return ans ;
    }
};