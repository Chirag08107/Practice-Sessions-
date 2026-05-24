#include <iostream>
#include <vector>
using namespace std;

vector<int> arr = {5, 10, 12, 13, 15, 18};
int target = 30;

void sumSubset(vector<int> subset, int sum, int index)
{
  if (sum == target)
  {
    for (int x : subset)
      cout << x << " ";
    cout << endl;
    return;
  }

  if (index == arr.size() || sum > target)
    return;

  subset.push_back(arr[index]);
  sumSubset(subset, sum + arr[index], index + 1);

  subset.pop_back();
  sumSubset(subset, sum, index + 1);
}

int main()
{
  vector<int> subset;
  cout << "Subsets with the given the sum are: " << endl;
  sumSubset(subset, 0, 0);
}