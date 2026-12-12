#pragma once

#include <cstddef>
#include <utility>
#include <vector>

namespace dromdp {

/**
 * @brief Undirected simple graph representation using adjacency lists.
 *
 * Vertices are 0-indexed in [0, n - 1]. Self-loops and duplicate edges
 * are excluded during construction.
 */
class Graph {
public:
    Graph() = default;
    explicit Graph(int n);
    Graph(int n, const std::vector<std::pair<int, int>>& edges);

    int num_vertices() const noexcept { return n_; }
    int num_edges() const noexcept { return m_; }

    const std::vector<int>& neighbors(int u) const;
    int degree(int u) const;
    bool is_isolated(int u) const;
    std::vector<int> isolated_vertices() const;

    const std::vector<int>& degrees_ascending() const noexcept { return degrees_asc_; }
    const std::vector<int>& degrees_descending() const noexcept { return degrees_desc_; }
    const std::vector<int>& vertices_with_degree(int deg) const;

private:
    int n_ = 0;
    int m_ = 0;
    std::vector<std::vector<int>> adj_;
    std::vector<int> degrees_asc_;
    std::vector<int> degrees_desc_;
    std::vector<std::vector<int>> degree_buckets_;
};

}  // namespace dromdp
