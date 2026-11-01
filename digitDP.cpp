#include<bits/stdc++.h>
using namespace std;


//Digit DP

/*
The concept is very simple, it is just the dynamic programming but this time we will try to place every digit in each place
Since we are trying out all possible combinations of digits, this is a dynamic programming concept
We will directly jump to questions
*/

//Counting Numbers
//This is from the CSES problem set. Here is the link : https://cses.fi/problemset/task/2220/
//We are asked to find the numbers between a and b but there is a problem
//When we build a number, we build it from 0, how to start such that the number we begin from is > a
//The answer is simple, calculate the answer for 0 to a and then from 0 to b and then subtract
//This function therefore will count the total numbers <=x whose adjacent digits are different 
int helper(int num,int lastDig,int bound){
    if(num>bound) return 0;
    int ans=0;
    for(int i=0;i<=9;i++){
        if(i==lastDig) continue;
        if(lastDig==-1 && i==0) continue;
        int newNum=num*10+i;
        if(newNum<=bound) ans+=1+helper(newNum,i,bound);
    }
    return ans;
}
int cntNumbers(int x){

    //We handle the case of 0 separately, therefore add 1 to answer
    return 1+helper(0,-1,x);
}
//This is exponential in nature
/*

To solve such question, we can't simply move forward like other dp problems
We need to understand first the changing states
First is idx, which is simply the index at which the digit is being filled
Next is tight, which takes value 0 or 1. when tight=0 it means that we can fill all the values at that index, there is no restriction
For eg when idx=0, we can't fill all values for eg if x=345, then at idx=0 we can't fill 4, therefore for that idx, tight=1, means restriction
Then is the third state which is specific for this problem as we need to remember the last placed digit
Third state is therefore prev

Also a thing to note down in this problem is that we build the number with leading zeroes
That is numbers are built like : 00011, 00101, 000341 etc
Since we only need to return the cnt of numbers, therefore keeping the leading zeroes doesn't matter as they don't change the value of the number
However in that case we might miss many numbers because look, 00012 is a valid number but this will be not counted as the prev pointer will indicate that there is a 0 before 
Hence we need yet another state, say leadingZeroes to check if there are leading zeroes or not
This state will be boolean and will turn false once we add a non zero digit
For eg consider 003, until now, leadingZeroes value is true, but as soon as 3 was added, it became false
Therefore if two adjacent zeroes are encountered when leadingZeroes value is false, that number will be skipped like 003002

We will also keep the number in string so to fetch the idx directly
*/


//The basic recursion code
int helper(string &s,int n,int idx,bool tight, int prevDig,bool lz){
    if(idx==n) return 1;

    //Lower bound will be 0
    int lb=0;

    //Upper bound will depend on the value of tight
    int ub=(tight? s[idx]-'0':9);

    int res=0;
    for(int dig=lb;dig<=ub;dig++){
        if(dig==prevDig && !lz) continue;
        res+=helper(s,n,idx+1,(tight && dig==ub),dig,(lz && dig==0));
    }
    return res;
}
int solve(int x){
    string s=to_string(x); //We needs idx info therefore string is better
    int n=s.size();
    return helper(s,n,0,true,-1,true);
}
//Exponential in nature

//Memoized version
//Since -1 can't be put in index therefore we can use 10 in place of -1
int helper(string &s,int n,int idx,bool tight, int prevDig,bool lz, int dp[20][2][11][2]){
    if(idx==n) return 1;
    if(dp[idx][tight][prevDig][lz]!=-1) return dp[idx][tight][prevDig][lz];

    //Lower bound will be 0
    int lb=0;

    //Upper bound will depend on the value of tight
    int ub=(tight? s[idx]-'0':9);

    int res=0;
    for(int dig=lb;dig<=ub;dig++){
        if(dig==prevDig && !lz) continue;
        res+=helper(s,n,idx+1,(tight && dig==ub),dig,(lz && dig==0),dp);
    }
    return dp[idx][tight][prevDig][lz]=res;
}
int solve(int x){
    string s=to_string(x); 
    int n=s.size();
    int dp[20][2][11][2];
    memset(dp,-1,sizeof(dp));
    return helper(s,n,0,true,10,true,dp);
}

//Tabulation
int solve(int x){
    string s=to_string(x);
    int n=s.size();
    int dp[20][2][11][2];
    memset(dp,-1,sizeof(dp));
    for(int tight=0;tight<=1;tight++){
        for(int prevDig=0;prevDig<=10;prevDig++){
            for(int lz=0;lz<=1;lz++) dp[n][tight][prevDig][lz]=1;
        }
    }

    for(int idx=n-1;idx>=0;idx--){
        for(int tight=0;tight<=1;tight++){
            int lb=0;
            int ub=(tight? s[idx]-'0':9);
            for(int prevDig=0;prevDig<=10;prevDig++){
                for(int lz=0;lz<=1;lz++){
                    int res=0;
                    for(int dig=lb;dig<=ub;dig++){
                        if(dig==prevDig && !lz) continue;
                        res+=dp[idx+1][(tight && dig==ub)][dig][(lz && dig==0)];
                    }
                    dp[idx][tight][prevDig][lz]=res;
                }
            }
        }
    }

    return dp[0][1][10][1];
}

//We can optimise it further but there is no need for that as it hardly matters since the array is fixed size
//We are still writing it just as a coding exercise
int solve(int x){
    string s=to_string(x);
    int n=s.size();
    int curr[2][11][2];
    int ahead[2][11][2];

    for(int tight=0;tight<=1;tight++){
        for(int prevDig=0;prevDig<=10;prevDig++){
            for(int lz=0;lz<=1;lz++) ahead[tight][prevDig][lz]=1;
        }
    }

    for(int idx=n-1;idx>=0;idx--){
        for(int tight=0;tight<=1;tight++){
            int lb=0;
            int ub=(tight? s[idx]-'0':9);
            for(int prevDig=0;prevDig<=10;prevDig++){
                for(int lz=0;lz<=1;lz++){
                    int res=0;
                    for(int dig=lb;dig<=ub;dig++){
                        if(dig==prevDig && !lz) continue;
                        res+=ahead[(tight && dig==ub)][dig][(lz && dig==0)];
                    }
                    curr[tight][prevDig][lz]=res;
                }
            }
        }
        memcpy(ahead,curr,sizeof(curr));
    }
    return curr[1][10][1];
}
//This can be further optimised to single dp style array
//But that would only save 44 size of array
//Not needed here


//Number of digit one : LEETCODE 233
int helper(string &str,int n,int idx,bool tight,int cntOnes){
    if(idx==n) return cntOnes;

    int lb=0;
    int ub=(tight? str[idx]-'0':9);

    int res=0;
    for(int dig=lb;dig<=ub;dig++){
        if(dig==1) res+=helper(str,n,idx+1,(tight && dig==ub),cntOnes+1);
        else res+=helper(str,n,idx+1,(tight && dig==ub),cntOnes);
    }
    return res;
}
int cntDigitOne(int n) {
    string str=to_string(n);
    int sz=str.size();
    return helper(str,sz,0,1,0);
}

//Memoization
int helper(string &str,int n,int idx,bool tight,int cntOnes,vector<vector<vector<int>>> &dp){
    if(dp[idx][tight][cntOnes]!=-1) return dp[idx][tight][cntOnes];
    if(idx==n) return dp[idx][tight][cntOnes]=cntOnes;

    int lb=0;
    int ub=(tight? str[idx]-'0':9);

    int res=0;
    for(int dig=lb;dig<=ub;dig++){
        if(dig==1) res+=helper(str,n,idx+1,(tight && dig==ub),cntOnes+1,dp);
        else res+=helper(str,n,idx+1,(tight && dig==ub),cntOnes,dp);
    }
    return dp[idx][tight][cntOnes]=res;
}
int countDigitOne(int n) {
    string str=to_string(n);
    int sz=str.size();
    vector<vector<vector<int>>> dp(sz+1,vector<vector<int>> (2,vector<int> (sz+1,-1)));
    return helper(str,sz,0,1,0,dp);
}

//Tabulation
int countDigitOne(int n) {
    string str=to_string(n);
    int sz=str.size();
    vector<vector<vector<long long>>> dp(sz+1,vector<vector<long long>> (2,vector<long long> (sz+1,0)));
    for(int tight=0;tight<=1;tight++){
        for(int cnt=0;cnt<=sz;cnt++) dp[sz][tight][cnt]=cnt;
    }

    for(int idx=sz-1;idx>=0;idx--){
        for(int tight=0;tight<=1;tight++){
            int lb=0;
            int ub=(tight? str[idx]-'0':9);
            for(int cntOnes=0;cntOnes<sz;cntOnes++){
                long long res=0;
                for(int dig=lb;dig<=ub;dig++){
                    if(dig==1) res+=dp[idx+1][(tight && dig==ub)][cntOnes+1];
                    else res+=dp[idx+1][(tight && dig==ub)][cntOnes];
                }
                dp[idx][tight][cntOnes]=res;
            }
        }
    }
    return (int)dp[0][1][0];
}

//Space Optimisation
int countDigitOne(int n) {
    string str=to_string(n);
    int sz=str.size();
    vector<vector<long long>> ahead(2,vector<long long> (sz+1,0));
    vector<vector<long long>> curr(2, vector<long long > (sz+1,0));
    for(int tight=0;tight<=1;tight++){
        for(int cnt=0;cnt<=sz;cnt++) ahead[tight][cnt]=cnt;
    }

    for(int idx=sz-1;idx>=0;idx--){
        for(int tight=0;tight<=1;tight++){
            int lb=0;
            int ub=(tight? str[idx]-'0':9);
            for(int cntOnes=0;cntOnes<sz;cntOnes++){
                long long res=0;
                for(int dig=lb;dig<=ub;dig++){
                    if(dig==1) res+=ahead[(tight && dig==ub)][cntOnes+1];
                    else res+=ahead[(tight && dig==ub)][cntOnes];
                }
                curr[tight][cntOnes]=res;
            }
        }
        ahead=curr;
    }
    return (int)curr[1][0];
}
//Further optimisation is quite tricky and not needed in this case


//Leetcode 1012
//Numbers with repeated Digits
int helper(int idx,bool tight,int bitmask,bool isRepeated,bool lz,string &s,int n){
    if(idx==n) return isRepeated;

    int lb=0;
    int ub=(tight? s[idx]-'0':9);
    int cnt=0;
    for(int dig=lb;dig<=ub;dig++){
        bool nextLz=lz && (dig==0);
        //Checking if the bit is already set
        if(!lz && (bitmask &(1<<dig))) cnt+=helper(idx+1,(tight && dig==ub),bitmask,true,nextLz,s,n);
        else{
            if(!nextLz) bitmask|=(1<<dig);
            cnt+=helper(idx+1,(tight && dig==ub),bitmask,isRepeated,nextLz,s,n);
            if(!nextLz) bitmask&=~(1<<dig);
        }
    }
    return cnt;
}
int numDupDigitsAtMostN(int n) {
    string str=to_string(n);
    int s=str.size();
    return helper(0,true,0,false,true,str,s);
}

//Memoization
int helper(int idx,bool tight,int bitmask,bool isRepeated,bool lz,string &s,int n,int dp[20][2][1024][2][2]){
    if(idx==n) return isRepeated;

    if(dp[idx][tight][bitmask][isRepeated][lz]!=-1) return dp[idx][tight][bitmask][isRepeated][lz];
    int lb=0;
    int ub=(tight? s[idx]-'0':9);
    int cnt=0;
    for(int dig=lb;dig<=ub;dig++){
        bool nextLz=lz && dig==0;
        //Checking if the bit is already set
        if(!lz && (bitmask &(1<<dig))) cnt+=helper(idx+1,(tight && dig==ub),bitmask,true,nextLz,s,n,dp);
        else{
            if(!nextLz) bitmask|=(1<<dig);
            cnt+=helper(idx+1,(tight && dig==ub),bitmask,isRepeated,nextLz,s,n,dp);
            if(!nextLz) bitmask&=~(1<<dig);
        }
    }
    return dp[idx][tight][bitmask][isRepeated][lz]=cnt;
}
int numDupDigitsAtMostN(int n) {
    string str=to_string(n);
    int s=str.size();
    int dp[20][2][1024][2][2];
    memset(dp,-1,sizeof(dp));
    return helper(0,true,0,false,true,str,s,dp);
}
//This is good enough
//There is no need for tabulation in this one

//There is another method to solve this, but that isn't of digit dp but uses combinatorics
//We are still writing it here as it solves this problem most optimally
//The method is simple, let nd be the cnt of all numbers whose every digit is different
//Then the answer would simply be n-nd
//This would give us all the numbers where atleast one digit is repeated

//Calculating nd
//For 1 digit, the total numbers can be 9
//For 2 digit, the total numbers can be 9*9(for second place we choose from 0-9, 10 choices, but we can't choose the number we choose before, therefore 9 choices)
//For 3 digit, the total numbers can be 9*9*8
//Similary, we arrive at the formula :  for x digits, nd=9*P(9,x-1)
//Here P is permuation function. Also x-1>=0 so x>=1 and x-1<=9 so x<=10
//Which is obvious, if we need to form a number with more than 10 digits, atleast one will be repeated

//Consider the number 5432
//First we find out all the numbers of three digits having unique digits
//Then we build numbers of 4 digits having unique digits
int p(int x){
    if(x<=1) return 1;
    int cnt=1;
    for(int i=2;i<=x;i++) cnt*=i;
    return cnt;
}
int numDupDigitsAtMostN(int n) {
    string s=to_string(n);
    int l=s.size();

    const int fact9=362880;

    //The sum smaller gives the cnt of all numbers whose all digits are unique and which are one digit less than n
    int sumSmaller=(9*fact9)/p(11-l);

    //Write the rest of the code to calculate the numbers with unique digits that are of n digits
}


//Non negative integers without consecutive ones in binary formm
//Idea is simple, since we only need the count, we form the binary number in string and then count
//Brute Force Recursion
int helper(int idx,bool tight,int prev,int n,string &s){
    if(idx==n) return 1;
    
    int cnt=0;

    int lb=0;
    int ub=(tight? s[idx]-'0':1);

    for(int dig=lb;dig<=ub;dig++){
        if(dig==1 && prev==dig) continue;
        cnt+=helper(idx+1,(tight && dig==ub),dig,n,s);
    }

    return cnt;
}
int noConsecOnesBinary(int n){
    if(n==0) return 1;
    string s;
    while(n>0){
        s+=(n&1)+'0';
        n>>=1;
    }
    reverse(s.begin(),s.end());
    int sz=s.size();

    return helper(0,1,-1,sz,s);
}

//Memoization
//No need of tabulation in this problem as the time complexity is already good and stack overflow isn't a issue
int helper(int idx,bool tight,int prev,int n,string &s,vector<vector<vector<int>>> &dp){
    if(idx==n) return 1;
    if(dp[idx][tight][prev]!=-1) return dp[idx][tight][prev];
    int cnt=0;

    int lb=0;
    int ub=(tight? s[idx]-'0':1);

    for(int dig=lb;dig<=ub;dig++){
        if(dig==1 && prev==dig) continue;
        cnt+=helper(idx+1,(tight && dig==ub),dig,n,s,dp);
    }

    return dp[idx][tight][prev]=cnt;
}
int noConsecOnesBinary(int n){
    if(n==0) return 1;
    string s;
    while(n>0){
        s+=(n&1)+'0';
        n>>=1;
    }
    reverse(s.begin(),s.end());

    int sz=s.size();
    vector<vector<vector<int>>> dp(sz,vector<vector<int>> (2,vector<int> (3,-1)));
    return helper(0,1,2,sz,s,dp);
}

//The best solution is not Digit DP. It's a Fibonacci-based DP on bits with
//Time: O(logn) (about 31 iterations for a 32-bit integer)
//Space: O(1)


//Numbers at most N Given Digit Set
//Leetcode 902
//Brute Force Recursive Approach
int helper(int idx,bool tight,bool lz,int n,string &s,vector<int> &digits){
    if(idx==n) return lz? 0:1;
    int lb=0;
    int ub=(tight? s[idx]-'0':digits.back());

    int ans=0;
    if(lz) ans+=helper(idx+1,(tight && ub==0),lz,n,s,digits);
    for(int dig:digits){
        if(dig>ub) continue;
        ans+=helper(idx+1,(tight && dig==ub),0,n,s,digits);
    }

    return ans;
}
int atMostNGivenDigitSet(vector<string>& digits, int n) {
    string s=to_string(n);
    vector<int> newDig;
    for(string st:digits) newDig.push_back(stoi(st));
    n=s.size();
    return helper(0,1,1,n,s,newDig);
}
//Helper will be called a total of n times. At each step, we have k choices
//Therefore time will be around k^n times
//Time Complexity will be O(k^n)
//Space Complexity will be O(k)


//Memoization
int helper(int idx,bool tight,bool lz,int n,string &s,vector<int> &digits,vector<vector<vector<int>>> &dp){
    if(idx==n) return lz? 0:1;
    if(dp[idx][tight][lz]!=-1) return dp[idx][tight][lz];
    int lb=0;
    int ub=(tight? s[idx]-'0':digits.back());

    int ans=0;
    if(lz) ans+=helper(idx+1,(tight && ub==0),lz,n,s,digits,dp);
    for(int dig:digits){
        if(dig>ub) continue;
        ans+=helper(idx+1,(tight && dig==ub),0,n,s,digits,dp);
    }

    return dp[idx][tight][lz]=ans;
}
int atMostNGivenDigitSet(vector<string>& digits, int n) {
    string s=to_string(n);
    vector<int> newDig;
    for(string st:digits){
        newDig.push_back(stoi(st));
    }
    n=s.size();
    vector<vector<vector<int>>> dp(n,vector<vector<int>> (2,vector<int> (2,-1)));

    return helper(0,1,1,n,s,newDig,dp);
}
//The time taken is to fill all the dp states which are n*2*2 in number along with the inner loop of k size
//Space will be used by the dp array and recursion stack space
//Time Complexity will be O(4nk)
//Space Complexity will be O(4n+k)

//No need of tabulation etc since it would only save little space while making the code hard to understand
//The most optimal approach is using the combinations trick
//Here is the solution


int main(){
}


This is a test updatekikikikisssssssssssssssssssssskjskkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkskskkskkksssssssskkkkkkkks