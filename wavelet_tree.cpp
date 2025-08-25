#include<bits/stdc++.h>
using namespace std;

class WaveletTree
{
    private :

        vector<vector<int>> C; // 1 based
        int s;
        vector<int> a;
    
    public :

        WaveletTree(vector<int>&_a)
        {
            a = _a;
            s = 1 + *max_element(_a.begin(),_a.end());
            C.resize(2*s);
            build(begin(_a),end(_a),0,s-1,0);
        }

        void build(vector<int>::iterator l , vector<int>::iterator r , int ss ,int se ,int si)
        {
            if(ss==se) 
            {
                return;
            }

            int m = (ss+se)/2;
            
            C[si].reserve(r-l+1);

            C[si].emplace_back(0);

            for(auto it = l ; it != r; it++)
            {
                C[si].emplace_back(C[si].back()+(*it<=m));
            }

            auto it = stable_partition(l,r, [&m](int i) {return i<=m;});

            build(l,it,ss,m,2*si+1);
            build(it,r,m+1,se,2*si+2);
        }

        // Count occurrences of number c in [1,i]. (first i numbers)
        int rank(int i,int c)
        {
 
            int lo = 0 , hi = s-1 , si = 0;
 
            while(hi > lo)
            {
                int m = (hi+lo)/2;
 
                if(c <= m)
                {
                    i = C[si][i];
                    si = 2*si+1;
                    hi = m;
                }
                else
                {   
                    i -= C[si][i];
                    lo = m+1;
                    si = 2*si+2;
                }
            }
 
            return i;
        }
 
        // Find the k-th smaintest element in range [i,j].
        int quantile(int i, int j, int k)
        {
            int lo = 0 , hi = s-1, si = 0;
            while(hi>lo)
            {
                int m = (hi+lo)/2;
                
                int cnt = C[si][j]-C[si][i-1]; // no of values in [i,j] that go to left
 
                if(k<=cnt)
                {
                    hi = m;
                    i = C[si][i-1]+1; // no of values in [1,i-1] that go to left + 1
                    j = C[si][j];
                    si = 2*si+1;
                }
                else
                {
                    k -= cnt;
                    lo = m+1;
                    i -= C[si][i-1];
                    j -= C[si][j];
                    si = 2*si+2;
                }
            }
 
            return hi;
        }
 
        int range(int i,int j, int ss,int se,int si, int a ,int b) //Counts number of numbers in range [a,b] in positions [i,j]
        {            
            if(a > se || b < ss || j<i) {return 0;}
            
            if(a <= ss && se <= b)
            {
                return j-i+1;
            }
 
            int m = (ss+se)/2;
 
            return (range(C[si][i-1]+1,C[si][j],ss,m,2*si+1,a,b) + range(i-C[si][i-1],j-C[si][j],m+1,se,2*si+2,a,b));
        }
 
        int range(int i,int j,int a,int b)
        {
            if(b<a || j<i) {return 0;}
            
            return range(i,j,0,s-1,0,a,b);
        }

        void swap_pos(int i) //update1 : swap values at i and i+1
        {
            int lo = 0 , hi = s-1, si = 0;

            int v1 = a[i-1] , v2 = a[i];
            int i1 = i;
            if(v1==v2) {return ;}

            swap(a[i-1],a[i]);

            while(hi>lo)
            {
                int m = (hi+lo)/2;
                if(max(v1,v2) <= m)
                {
                    i1 = C[si][i1];
                    hi = m , si = 2*si+1;
                }
                else if(min(v1,v2) > m)
                {
                    i1 -= C[si][i1];
                    lo = m+1, si = 2*si+2;
                }
                else
                {
                    if(v1<v2)
                    {
                        C[si][i1] -= 1;
                    }
                    else
                    {
                        C[si][i1] += 1;
                    }
                    break;
                }
            }
        }

        //toggle need to implement another DS for sum query in every node

        void pushback(int v)
        {
            int lo = 0 , hi = s-1, si = 0;

            a.emplace_back(v);

            while(hi>lo)
            {
                int m = (hi+lo)/2;
                if(v <= m)
                {
                    C[si].emplace_back(C[si].back()+1);
                    hi = m , si = 2*si+1;
                }
                else 
                {
                    C[si].emplace_back(C[si].back());
                    lo = m+1, si = 2*si+2;
                }
            }
        }

        void popback()
        {
            int lo = 0 , hi = s-1, si = 0;

            int v = a.back();
            a.pop_back();

            while(hi>lo)
            {
                int m = (hi+lo)/2;
                C[si].pop_back();
                if(v <= m)
                {
                    hi = m , si = 2*si+1;
                }
                else 
                {
                    lo = m+1, si = 2*si+2;
                }
            }
        }

        //can also do pushfront popfront but needs a deque for O(1)
};

int main ()
{
    vector<int> a {4,5,1,10,7,7,2,2,6,9,16,4,9,20,10};
    
    WaveletTree tree(a);

    cout << tree.rank(11,4) << "\n" ;//1
    cout << tree.rank(12,4) << "\n" ;//2

    cout << tree.quantile(3,5,3) << "\n"; //10
    cout << tree.quantile(1,8,3) << "\n"; //2

    cout << tree.range(3,14,6,9) << "\n"; //5
    cout << tree.range(4,15,10,20) << "\n"; //4 

    cout << tree.rank(3,1) << "\n"; //1
    tree.swap_pos(3);
    cout << tree.rank(3,1) << "\n"; //0

    cout << tree.range(1,11,4,15) << "\n"; //7
    tree.swap_pos(11);
    cout << tree.range(1,11,4,15) << "\n"; //8

    cout << tree.rank(a.size(),10) << "\n"; //2;
    tree.popback();
    a.pop_back();
    cout << tree.rank(a.size(),10) << "\n"; //1;
    
    cout << tree.rank(a.size(),16) << "\n"; //1;
    tree.pushback(16);
    a.push_back(16);
    cout << tree.rank(a.size(),16) << "\n"; //2;

}