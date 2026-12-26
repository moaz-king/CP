struct CoordinateCompression {
  const int inf = 1e9;
  vector<int> a;

  CoordinateCompression(vector<int> &A) {
    a.push_back(-inf);
    for (auto x : A) {
      a.push_back(x);
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    a.push_back(inf);
  }

  int idx(int x) { return lower_bound(a.begin(), a.end(), x) - a.begin(); }

  int size() { return a.size(); }
};