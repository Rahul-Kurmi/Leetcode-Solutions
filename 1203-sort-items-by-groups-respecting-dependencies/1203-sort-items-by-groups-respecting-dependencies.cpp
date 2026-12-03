class Solution {
public:
    vector<int> topoSort(unordered_map<int, vector<int>>& adj, vector<int>& indegree)  {
	    queue<int> que;

	    //1. Fill que, indegree with 0
	    for(int i = 0; i < adj.size(); i++) {
	        if(indegree[i] == 0) {
	            que.push(i);
	        }
	    }
	    
	    //2. Simple BFS
	    vector<int> result;
	    while(!que.empty()) {
	        int u = que.front();
	        result.push_back(u);
	        que.pop();
	        
	        for(int &v : adj[u]) {
	            indegree[v]--;
	            
	            if(indegree[v] == 0) {
	                que.push(v);
	            }
	            
	        }
	    }
	    
	    return result.size() == adj.size() ? result : vector<int>();
	}

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // let's first create Group Graph 
        // where we will have which group came before another group
        for(int i = 0 ; i < n ; i++){
            if(group[i] == -1){
                group[i] = m++ ; 
                // marking all the -1 with a new group after m 
                // as here every node with -1 means not in any group 
                // but we have to get group graph and all -1 does not mean same group
                // thus every -1 goes into seperate group
            }
        }

        // STEP 1 : Make item graph and item indegree (for topoSort)
        unordered_map<int , vector<int>> itemGraph;
        vector<int> itemIndegree(n , 0);

        for(int i = 0; i < n ; i++){
            // As used unordered_map --> initilize empty vector for each item
            // As we will have items with no connection loner --> means empty 
            // thus to keep track of those --> we pre-initialize 
            // USE --> vector<vector<int>> --> to skip this step
            itemGraph[i] = vector<int>() ; 
        }

        // STEP 2 : make groupGraph and groupIndegree
        unordered_map<int , vector<int>> groupGraph;
        vector<int> groupIndegree(m , 0) ; // m will be increased to relevant size

        for(int i = 0 ; i < m ; i++){
            groupGraph[i] = vector<int>();
        }

        // STEP 3:  fill those graph and indegrees
        for(int i = 0 ; i < n ; i++){
            for(int prev : beforeItems[i]){
                itemGraph[prev].push_back(i); // node prev --> i 
                // prev will come before i --> indegree of i increased
                itemIndegree[i]++;

                // both not in same group
                if(group[i] != group[prev]){
                    // and prev came before i, thus prevGroup should come before iGroup
                    int prevItemGroup = group[prev];
                    int currItemGroup = group[i];

                    // prevItemGroup ---> currItemGroup
                    groupGraph[prevItemGroup].push_back(currItemGroup);
                    groupIndegree[currItemGroup]++;
                }
            }
        }

        // STEP 4 : topological sort for Item and group
        vector<int> itemOrder = topoSort(itemGraph , itemIndegree);
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);

        // now we have to push all the same items group together
        unordered_map<int , vector<int>> groupToItemOrder;

        for(int &item : itemOrder){
            // this item belongs to which group
            int itemGroup = group[item];
            groupToItemOrder[itemGroup].push_back(item);
        } 


        // now we have correct item order that are present in their respective group
        vector<int> result ;

        for(int &group : groupOrder){
            result.insert(result.end() , groupToItemOrder[group].begin() , groupToItemOrder[group].end());
        }

        return result ;
    }
};