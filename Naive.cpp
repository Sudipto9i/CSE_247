#include<bits/stdc++.h>
using namespace std;
void naive(string text, string pattern)
{
    int n = text.size() , m = pattern.size();
    // n = text.size() --> Text length
    // m = pattern.size() --> Pattern length
    // i = 0 Starting position
    for(int i=0 ; i<= n-m ; i++)
    {
        int j = 0; // j = 0 Pattern matching position
        // text[i+j]==pattern[j] -> Compare characters
        while(j<m && text[i+j]==pattern[j])
        {
            j++;// Move to next character
        }
        if(j==m)// Entire pattern matched
        {
            cout<<"Found at index "<<i<<endl;
        }
    }
}
int main()
{
    string text = "ABABCABC";
    string pattern = "ABC";
    naive(text, pattern);
    return 0;
}
