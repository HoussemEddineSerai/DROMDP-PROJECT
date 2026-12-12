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

}  // namespace dromdp
