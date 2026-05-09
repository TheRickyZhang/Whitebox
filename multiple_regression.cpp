#include <bits/stdc++.h>
using namespace std;

class LinearRegression {
private:
  double lr, tol;
  int max_iters;

  int n = 0, d = 0;
  vector<double> w;
  double b = 0;

  vector<double> mean, stdev;
  vector<double> hist;

  double normVal(double x, int j) const {
    if (stdev[j] == 0) return 0;
    return (x - mean[j]) / stdev[j];
  }

  double predictNorm(const vector<double>& x) const {
    double res = b;
    for (int j = 0; j < d; ++j) {
      res += w[j] * x[j];
    }
    return res;
  }

  double mse(const vector<vector<double>>& X, const vector<double>& y) const {
    double res = 0;

    for (int i = 0; i < n; ++i) {
      double err = predictNorm(X[i]) - y[i];
      res += err * err;
    }

    return res / n;
  }

public:
  LinearRegression(double learning_rate, int max_iterations, double tolerance)
      : lr(learning_rate), tol(tolerance), max_iters(max_iterations) {}

  void fit(vector<vector<double>> X, const vector<double>& y) {
    n = X.size();
    d = X[0].size();

    w.assign(d, 0);
    b = 0;

    mean.assign(d, 0);
    stdev.assign(d, 0);
    hist.clear();

    // Compute feature means.
    for (int j = 0; j < d; ++j) {
      for (int i = 0; i < n; ++i) {
        mean[j] += X[i][j];
      }
      mean[j] /= n;
    }

    // Compute feature standard deviations.
    for (int j = 0; j < d; ++j) {
      for (int i = 0; i < n; ++i) {
        double diff = X[i][j] - mean[j];
        stdev[j] += diff * diff;
      }
      stdev[j] = sqrt(stdev[j] / n);
    }

    // Normalize training data in-place.
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < d; ++j) {
        X[i][j] = normVal(X[i][j], j);
      }
    }

    // Initial loss before any update.
    hist.push_back(mse(X, y));

    for (int it = 0; it < max_iters; ++it) {
      vector<double> dw(d, 0);
      double db = 0;

      // Batch gradients.
      for (int i = 0; i < n; ++i) {
        double pred = predictNorm(X[i]);
        double err = pred - y[i];

        db += err;

        for (int j = 0; j < d; ++j) {
          dw[j] += err * X[i][j];
        }
      }

      db = 2.0 * db / n;
      for (int j = 0; j < d; ++j) {
        dw[j] = 2.0 * dw[j] / n;
      }

      // Simultaneous update.
      for (int j = 0; j < d; ++j) {
        w[j] -= lr * dw[j];
      }
      b -= lr * db;

      double curr_loss = mse(X, y);
      hist.push_back(curr_loss);

      if (abs(hist.back() - hist[hist.size() - 2]) < tol) {
        break;
      }
    }
  }

  double predict(const vector<double>& x) const {
    vector<double> nx(d);

    for (int j = 0; j < d; ++j) {
      nx[j] = normVal(x[j], j);
    }

    return predictNorm(nx);
  }

  vector<double> loss_history() const {
    return hist;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, d, max_iterations;
  double learning_rate, tolerance;

  cin >> n >> d >> learning_rate >> max_iterations >> tolerance;

  vector<vector<double>> X(n, vector<double>(d));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < d; ++j) {
      cin >> X[i][j];
    }
  }

  vector<double> y(n);
  for (int i = 0; i < n; ++i) {
    cin >> y[i];
  }

  LinearRegression model(learning_rate, max_iterations, tolerance);
  model.fit(X, y);

  int q;
  cin >> q;

  cout << fixed << setprecision(4);

  while (q--) {
    vector<double> x(d);
    for (int j = 0; j < d; ++j) {
      cin >> x[j];
    }

    cout << model.predict(x) << '\n';
  }

  return 0;
}
