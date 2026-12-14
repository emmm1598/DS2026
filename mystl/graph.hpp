#ifndef MYSTL_GRAPH_HPP
#define MYSTL_GRAPH_HPP

#include <limits>
#include <stdexcept>

#include "queue.hpp"
#include "vector.hpp"

namespace mystl {

class graph {
private:
    size_type n_;
    vector<vector<int>> matrix_;

    void check_vertex(size_type vertex) const {
        if (vertex >= n_) throw std::out_of_range("mystl::graph vertex out of range");
    }

public:
    explicit graph(size_type n = 0)
        : n_(n), matrix_(n, vector<int>(n, 0)) {}

    size_type size() const noexcept { return n_; }

    bool has_edge(size_type u, size_type v) const {
        check_vertex(u);
        check_vertex(v);
        return matrix_[u][v] > 0;
    }

    int weight(size_type u, size_type v) const {
        check_vertex(u);
        check_vertex(v);
        return matrix_[u][v];
    }

    void add_edge(size_type u, size_type v, int w) {
        check_vertex(u);
        check_vertex(v);
        if (u == v) throw std::invalid_argument("mystl::graph self loop");
        if (w <= 0) throw std::invalid_argument("mystl::graph weight must be positive");
        matrix_[u][v] = w;
        matrix_[v][u] = w;
    }

    void remove_edge(size_type u, size_type v) {
        check_vertex(u);
        check_vertex(v);
        matrix_[u][v] = 0;
        matrix_[v][u] = 0;
    }

    bool bfs_path(size_type start, size_type target, vector<size_type>& path) const {
        check_vertex(start);
        check_vertex(target);
        path.clear();
        if (start == target) {
            path.push_back(start);
            return true;
        }
        vector<int> previous(n_, -1);
        vector<bool> visited(n_, false);
        mystl::queue<size_type> pending;
        visited[start] = true;
        pending.push(start);
        while (!pending.empty()) {
            size_type current = pending.front();
            pending.pop();
            for (size_type next = 0; next < n_; ++next) {
                if (matrix_[current][next] > 0 && !visited[next]) {
                    visited[next] = true;
                    previous[next] = static_cast<int>(current);
                    if (next == target) {
                        size_type cursor = target;
                        while (cursor != start) {
                            path.push_back(cursor);
                            cursor = static_cast<size_type>(previous[cursor]);
                        }
                        path.push_back(start);
                        vector<size_type> reverse;
                        for (size_type i = path.size(); i > 0; --i) reverse.push_back(path[i - 1]);
                        path = reverse;
                        return true;
                    }
                    pending.push(next);
                }
            }
        }
        return false;
    }

    bool dijkstra_path(size_type start, size_type target,
                       vector<size_type>& path, long long& total_distance) const {
        check_vertex(start);
        check_vertex(target);
        path.clear();
        total_distance = 0;
        const long long infinity = std::numeric_limits<long long>::max() / 4;
        vector<long long> distance(n_, infinity);
        vector<int> previous(n_, -1);
        vector<bool> used(n_, false);
        distance[start] = 0;
        for (size_type round = 0; round < n_; ++round) {
            size_type current = n_;
            long long best = infinity;
            for (size_type i = 0; i < n_; ++i) {
                if (!used[i] && distance[i] < best) {
                    best = distance[i];
                    current = i;
                }
            }
            if (current == n_) break;
            if (current == target) break;
            used[current] = true;
            for (size_type next = 0; next < n_; ++next) {
                int w = matrix_[current][next];
                if (w > 0 && !used[next]) {
                    long long candidate = distance[current] + w;
                    if (candidate < distance[next]) {
                        distance[next] = candidate;
                        previous[next] = static_cast<int>(current);
                    }
                }
            }
        }
        if (distance[target] == infinity) return false;
        total_distance = distance[target];
        size_type cursor = target;
        while (cursor != start) {
            path.push_back(cursor);
            if (previous[cursor] < 0) {
                path.clear();
                total_distance = 0;
                return false;
            }
            cursor = static_cast<size_type>(previous[cursor]);
        }
        path.push_back(start);
        vector<size_type> reverse;
        for (size_type i = path.size(); i > 0; --i) reverse.push_back(path[i - 1]);
        path = reverse;
        return true;
    }
};

}  // namespace mystl

#endif
