#pragma once

#include "dromdp/graph.hpp"
#include <string>

namespace dromdp {

/**
 * @brief Parse an undirected graph from a Matrix Market (.mtx) file.
 *
 * Supports `coordinate pattern symmetric` files:
 * - Skips `%` comment lines and blank lines.
 * - Converts 1-based vertex indices to 0-based.
 * - Ignores self-loops (u == v).
 * - Deduplicates undirected edges.
 *
 * @throws std::runtime_error if the file cannot be opened or is malformed.
 */
Graph parse_mtx(const std::string& filepath);

/**
 * @brief Save a deduplicated, self-loop-free, 0-based simple undirected graph
 *        in minimal compressed text format (`n m` followed by sorted `u v`, u < v).
 *
 * @throws std::runtime_error if the output file cannot be opened.
 */
void save_clean_graph_txt(const Graph& g, const std::string& out_filepath);

/**
 * @brief Load a clean compressed `.txt` graph (`n m` followed by `m` lines of `u v`)
 *        directly into `Graph(n, edges)` without comment-parsing overhead.
 *
 * @throws std::runtime_error if the file cannot be opened or is malformed.
 */
Graph load_clean_graph_txt(const std::string& txt_filepath);

}  // namespace dromdp
