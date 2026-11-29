class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        // Initialize parent array for Union-Find data structure
        // Each person is initially their own parent (separate groups)
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
      
        // Find function with path compression
        // Returns the root parent of a given node
        function<int(int)> find = [&](int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);  // Path compression
            }
            return parent[x];
        };
      
        // Result vector to store whether each request can be approved
        vector<bool> result;
      
        // Process each friend request
        for (auto& request : requests) {
            int person1 = request[0];
            int person2 = request[1];
          
            // Find the root parents of both persons
            int root1 = find(person1);
            int root2 = find(person2);
          
            // If they're already in the same group, the request is automatically approved
            if (root1 == root2) {
                result.push_back(true);
            } else {
                // Check if merging these two groups would violate any restrictions
                bool canMerge = true;
              
                for (auto& restriction : restrictions) {
                    int restrictedRoot1 = find(restriction[0]);
                    int restrictedRoot2 = find(restriction[1]);
                  
                    // Check if merging would connect restricted pairs
                    // This happens when one restricted person is in group1 and the other in group2
                    if ((root1 == restrictedRoot1 && root2 == restrictedRoot2) || 
                        (root1 == restrictedRoot2 && root2 == restrictedRoot1)) {
                        canMerge = false;
                        break;
                    }
                }
              
                result.push_back(canMerge);
              
                // If the merge is allowed, unite the two groups
                if (canMerge) {
                    parent[root1] = root2;  // Union operation
                }
            }
        }
      
        return result;
    }
};
