#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
private:
    int n;
    vector<long long> tree;

    long long merge(long long leftValue, long long rightValue) const {
        return leftValue + rightValue;
    }

    void build(const vector<long long>& values, int node, int left, int right) {
        if (left == right) {
            tree[node] = values[left];
            return;
        }

        int mid = left + (right - left) / 2;
        build(values, node * 2, left, mid);
        build(values, node * 2 + 1, mid + 1, right);

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int node, int left, int right, int index, long long value) {
        if (left == right) {
            tree[node] = value;
            return;
        }

        int mid = left + (right - left) / 2;
        if (index <= mid) {
            update(node * 2, left, mid, index, value);
        } else {
            update(node * 2 + 1, mid + 1, right, index, value);
        }

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    long long query(int node, int left, int right, int queryLeft, int queryRight) const {
        if (queryLeft <= left && right <= queryRight) {
            return tree[node];
        }

        int mid = left + (right - left) / 2;
        if (queryRight <= mid) {
            return query(node * 2, left, mid, queryLeft, queryRight);
        }
        if (queryLeft > mid) {
            return query(node * 2 + 1, mid + 1, right, queryLeft, queryRight);
        }

        long long leftResult = query(node * 2, left, mid, queryLeft, queryRight);
        long long rightResult = query(node * 2 + 1, mid + 1, right, queryLeft, queryRight);
        return merge(leftResult, rightResult);
    }

    void validateIndex(int index) const {
        if (index < 0 || index >= n) {
            throw out_of_range("index is out of range");
        }
    }

    void validateRange(int left, int right) const {
        if (left < 0 || right >= n || left > right) {
            throw out_of_range("query range is invalid");
        }
    }

public:
    explicit SegmentTree(const vector<long long>& values) {
        if (values.empty()) {
            throw invalid_argument("segment tree cannot be built from an empty array");
        }

        n = static_cast<int>(values.size());
        tree.assign(n * 4, 0);
        build(values, 1, 0, n - 1);
    }

    void update(int index, long long value) {
        validateIndex(index);
        update(1, 0, n - 1, index, value);
    }

    long long query(int left, int right) const {
        validateRange(left, right);
        return query(1, 0, n - 1, left, right);
    }
};

int main() {
    vector<long long> values = {1, 3, 5, 7, 9, 11};
    SegmentTree segmentTree(values);

    cout << segmentTree.query(1, 3) << '\n';

    segmentTree.update(2, 10);

    cout << segmentTree.query(1, 3) << '\n';

    return 0;
}
