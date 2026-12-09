template <typename T = int>
struct Matrix {
  int rows{}, cols{};
  vector<T> mat;

  Matrix() = default;
  Matrix(int r, int c, T init = T{}) : rows(r), cols(c), mat(r * c, init) {}
  Matrix(initializer_list<initializer_list<T>> list) : rows(list.size()), cols(list.size() ? list.begin()->size() : 0) {
    mat.reserve(rows * cols);
    for (const auto& row : list) {
      if (row.size() != cols) {
        throw invalid_argument("All rows must have the same length");
      }
      mat.insert(mat.end(), row.begin(), row.end());
    }
  }

  static Matrix identity(int n) {
    Matrix m(n, n);
    for (int i = 0; i < n; ++i) {
      m(i, i) = T{1};
    }
    return m;
  }

  T& operator()(int r, int c) { return mat[r * cols + c]; }
  const T& operator()(int r, int c) const { return mat[r * cols + c]; }
  T& at(int r, int c) {
    if (r >= rows || c >= cols) {
      throw out_of_range("Matrix index out of range");
    }
    return (*this)(r, c);
  }
  const T& at(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
      throw out_of_range("Matrix index out of range");
    }
    return (*this)(r, c);
  }

  Matrix transpose() const {
    Matrix t(cols, rows);
    for (int i = 0; i < rows; ++i) {
      for (int j = 0; j < cols; ++j) {
        t(j, i) = (*this)(i, j);
      }
    }
    return t;
  }

  Matrix& operator+=(const Matrix& o) {
    checkSameShape(o);
    for (int i = 0; i < int(mat.size()); ++i) {
      mat[i] += o.mat[i];
    }
    return *this;
  }

  Matrix& operator-=(const Matrix& o) {
    checkSameShape(o);
    for (int i = 0; i < int(mat.size()); ++i) {
      mat[i] -= o.mat[i];
    }
    return *this;
  }

  Matrix& operator*=(const T& s) {
    for (auto& x : mat) {
      x *= s;
    }
    return *this;
  }

  Matrix& operator/=(const T& s) {
    for (auto& x : mat) {
      x /= s;
    }
    return *this;
  }

  Matrix& operator*=(const Matrix& o) { return *this = *this * o; }
  Matrix operator+() const { return *this; }
  Matrix operator-() const {
    Matrix r(*this);
    for (auto& x : r.mat) {
      x = -x;
    }
    return r;
  }

  friend Matrix operator+(Matrix a, const Matrix& b) { return a += b; }
  friend Matrix operator-(Matrix a, const Matrix& b) { return a -= b; }

  friend Matrix operator*(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows) {
      throw invalid_argument("dimension mismatch");
    }
    Matrix r(a.rows, b.cols);
    for (int i = 0; i < a.rows; ++i) {
      for (int k = 0; k < a.cols; ++k) {
        const T val = a(i, k);
        for (int j = 0; j < b.cols; ++j) {
          r(i, j) += val * b(k, j);
        }
      }
    }
    return r;
  }

  friend Matrix operator*(Matrix m, const T& s) { return m *= s; }
  friend Matrix operator*(const T& s, Matrix m) { return m *= s; }
  friend Matrix operator/(Matrix m, const T& s) { return m /= s; }

  friend bool operator==(const Matrix& a, const Matrix& b) {
    return a.rows == b.rows && a.cols == b.cols && a.mat == b.mat;
  }
  friend bool operator!=(const Matrix& a, const Matrix& b) { return !(a == b); }

  friend ostream& operator<<(ostream& os, const Matrix& m) {
    for (int i = 0; i < m.rows; ++i) {
      os << "[ ";
      for (int j = 0; j < m.cols; ++j) {
        os << m(i, j) << ' ';
      }
      os << "]\n";
    }
    return os;
  }

 private:
  void checkSameShape(const Matrix& o) const {
    if (rows != o.rows || cols != o.cols) {
      throw invalid_argument("dimension mismatch");
    }
  }
};