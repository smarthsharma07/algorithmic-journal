class Solution {
    double solve(const vector<int>& nums, int l , int r){
        if (l == r){
            return 1.0;
        }
        int mid = (l+r)/2;
        double ans = solve(nums,l,mid) + solve(nums,mid+1,r);
        int nR = r - mid;
        vector<int> Rmx(nR), Rmn(nR);
        vector<double> prefRmx(nR+1,0.0);
        vector<double> prefInvRmn(nR+1,0.0);
        vector<double> prefRatio(nR+1,0.0);
        int curMx= nums[mid+1] , curMn = nums[mid+1];
        for (int k = 0; k<nR;++k){
            int val = nums[mid+1+k];
            curMx=max(curMx,val);
            curMn = min(curMn,val);
            Rmx[k] = curMx;
            Rmn[k] = curMn;
            prefRmx[k+1] = prefRmx[k] + (double)curMx;
            prefInvRmn[k+1] = prefInvRmn[k] +1.0/(double)curMn;
            prefRatio[k+1] = prefRatio[k] + (double)curMx/(double)curMn;
        }
        int p = 0, q=0;
        int Lmx = nums[mid], Lmn = nums[mid];
        for (int i = mid; i>=l;--i){
            Lmx= max(Lmx,nums[i]);
            Lmn = min(Lmn,nums[i]);
            while(p<nR && Rmx[p]<=Lmx){
                ++p;
            }
            while(q<nR && Rmn[q]>=Lmn){
                ++q;
            }
            int lo = min(p,q);
            int hi = max(p,q);
            ans += (double)lo * ((double)Lmx/(double)Lmn);
            ans+= prefRatio[nR] - prefRatio[hi];
            if(p<q){
                ans+=(prefRmx[q]-prefRmx[p])/(double)Lmn;
            }
            else if (p>q){
                ans+=(double)Lmx*(prefInvRmn[p]-prefInvRmn[q]);
            }
        }
        return ans;
    }
public:
    double extremumRatioSum(vector<int>& nums) {
        return solve(nums,0,(int)nums.size()-1);
    }
};