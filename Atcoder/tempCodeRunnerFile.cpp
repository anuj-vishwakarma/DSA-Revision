for(int i=0; i<n && k>0; ++i){
        if(vis[vec[i][1]] == 0){
            value += vec[i][0];
            k--;
        }
    }
