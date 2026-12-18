// KMP = Knuth-Moris-Pratt Algorithm
// Naive starts matching again from zero after a mismatch.
// KMP does something smarter.
// It uses the LPS array to avoid repeating comparisons.
// First understand LPS 
// LPS = Longest Proper Prefix which is also Suffix.
// Example: ABABC 
// Index	Character	LPS
// 0	        A	     0
// 1	        B	     0
// 2	        A	     1
// 3	        B	     2
// 4	        C	     0
// Why is LPS of ABAB equal to 2?
//         ABAB
//         Prefix = AB 
//     A proper prefix excludes the entire string.
//         Suffix = AB 
//            LPS = 2 
// The longest matching prefix and suffix is AB, whose length is 2.
#include<bits/stdc++.h>
using namespace std;

// Build LPS array
void buildLPS(string pattern, vector<int>& lps)
{
    int j=0;// Length of previous matching prefix
    for(int i=1; i<pattern.size(); )// Start from second character
    {
        if(pattern[i]==pattern[j])// Characters match
        {
            lps[i++] == ++j;// Increase match length and store it 
        }else if(j>0)
        {
            j = lps[j-1];// Fall back to previous prefix 
        }else{
            lps[i++] = 0;// No matching prefix; store zero
        }
    }
}
// KMP searching 
void KMP(string text, string pattern)
{
    int n = text.size(), m = pattern.size();
    vector<int> lps(m,0);

    buildLPS(pattern,lps);
    int i=0, j=0;// Start both pointers 
    while(i<n)
    {
        if(text[i]==pattern[j]) // Characters match
        {
            i++;
            j++;
        }
        if(j==m)// Full pattern found 
        {
            cout<<"Found at index "<<i-j<<endl;
            j = lps[j-1];
            // Continue without restarting
        }
        else if(i<n && text[i]!=pattern[j])
        {
            if(j>0)
            {
                j = lps[j-1];
            }else{
                i++;
            }
        }
    }
}
int main()
{
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABCABAB";  
    KMP(text,pattern);
}
