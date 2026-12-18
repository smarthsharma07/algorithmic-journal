class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n,6);
        set<string> configurations;
        for (int mask=0;mask<16;mask++){
            int cnt = __builtin_popcount(mask);
            if(cnt>presses || (presses-cnt)%2!=0){
                continue;
            }
            string bulbs(n,'1');
            for (int i = 0 ; i<n;i++){
                bool flip = false;
                if (mask & 1){
                    flip = !flip;
                }
                if ((mask & 2) && (i + 1) % 2 == 0)
                    flip = !flip;
                if ((mask & 4) && (i + 1) % 2 == 1)
                    flip = !flip;
                if ((mask & 8) && i % 3 == 0)
                    flip = !flip;
                if(flip) {
                    bulbs[i] = '0';
                }
            }
            configurations.insert(bulbs);

        }
        return configurations.size();
        
    }
};