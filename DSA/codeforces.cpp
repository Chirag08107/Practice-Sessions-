#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
  int t;
  cin >> t;
  while (t--)
  {
    int n;
    cin >> n;
    vector<int> per(n);
    vector<bool> sorted(n + 1, false);

    for (int i = 0; i < n; i++)
    {
      cin >> per[i];
      if (per[i] > 0)
        sorted[per[i]] = true;
    }

    vector<int> missed;
    for (int i = 1; i <= n; i++)
    {
      if (!sorted[i])
        missed.push_back(i);
    }

    if (missed.empty())
    {
      cout << 0 << endl;
      continue;
    }

    int m1 = *min_element(missed.begin(), missed.end());
    int m2 = *max_element(missed.begin(), missed.end());
    cout << m1 - m2 + 1 << endl;
  }
}
