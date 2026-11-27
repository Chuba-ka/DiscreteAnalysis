#include <algorithm>
#include <cstddef>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

class BipartiteGraph {
public:
    explicit BipartiteGraph(int vertexCount)
        : adjacency_(vertexCount), color_(vertexCount, -1) {}

    void AddEdge(int first, int second) {
        adjacency_[first].push_back(second);
        adjacency_[second].push_back(first);
    }

    void Prepare() {
        for (auto& neighbors : adjacency_) {
            std::sort(neighbors.begin(), neighbors.end());
        }

        std::queue<int> pending;
        for (int start = 0; start < VertexCount(); ++start) {
            if (color_[start] != -1) {
                continue;
            }
            color_[start] = 0;
            pending.push(start);
            while (!pending.empty()) {
                int vertex = pending.front();
                pending.pop();
                for (int neighbor : adjacency_[vertex]) {
                    if (color_[neighbor] == -1) {
                        color_[neighbor] = color_[vertex] ^ 1;
                        pending.push(neighbor);
                    }
                }
            }
        }
    }

    int VertexCount() const {
        return static_cast<int>(adjacency_.size());
    }

    int Color(int vertex) const { return color_[vertex]; }

    const std::vector<int>& Neighbors(int vertex) const {
        return adjacency_[vertex];
    }

private:
    std::vector<std::vector<int>> adjacency_;
    std::vector<int> color_;
};

class KuhnMatcher {
public:
    explicit KuhnMatcher(const BipartiteGraph& graph)
        : graph_(graph), matchedLeft_(graph.VertexCount(), -1),
          visited_(graph.VertexCount(), 0) {
        path_.reserve(graph.VertexCount());
    }

    std::vector<std::pair<int, int>> FindMaximumMatching() {
        std::fill(matchedLeft_.begin(), matchedLeft_.end(), -1);
        std::fill(visited_.begin(), visited_.end(), 0);
        iteration_ = 0;

        for (int vertex = 0; vertex < graph_.VertexCount(); ++vertex) {
            if (graph_.Color(vertex) == 0 && !graph_.Neighbors(vertex).empty()) {
                ++iteration_;
                Augment(vertex);
            }
        }

        std::vector<std::pair<int, int>> result;
        for (int right = 0; right < graph_.VertexCount(); ++right) {
            int left = matchedLeft_[right];
            if (left != -1) {
                result.emplace_back(std::min(left, right) + 1,
                                    std::max(left, right) + 1);
            }
        }
        std::sort(result.begin(), result.end());
        return result;
    }

private:
    struct Frame {
        int vertex;
        int incomingRight;
        std::size_t nextNeighbor;
    };

    bool Augment(int start) {
        path_.clear();
        path_.push_back({start, -1, 0});
        visited_[start] = iteration_;

        while (!path_.empty()) {
            Frame& frame = path_.back();
            const auto& neighbors = graph_.Neighbors(frame.vertex);
            if (frame.nextNeighbor == neighbors.size()) {
                path_.pop_back();
                continue;
            }

            int right = neighbors[frame.nextNeighbor++];
            int left = matchedLeft_[right];
            if (left == -1) {
                for (auto it = path_.rbegin(); it != path_.rend(); ++it) {
                    matchedLeft_[right] = it->vertex;
                    right = it->incomingRight;
                }
                return true;
            }
            if (visited_[left] != iteration_) {
                visited_[left] = iteration_;
                path_.push_back({left, right, 0});
            }
        }
        return false;
    }

    const BipartiteGraph& graph_;
    std::vector<int> matchedLeft_;
    std::vector<int> visited_;
    std::vector<Frame> path_;
    int iteration_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int vertexCount, edgeCount;
    if (!(std::cin >> vertexCount >> edgeCount)) {
        return 0;
    }

    BipartiteGraph graph(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int first, second;
        std::cin >> first >> second;
        graph.AddEdge(first - 1, second - 1);
    }
    graph.Prepare();

    KuhnMatcher matcher(graph);
    const auto matching = matcher.FindMaximumMatching();
    std::cout << matching.size() << '\n';
    for (const auto& edge : matching) {
        std::cout << edge.first << ' ' << edge.second << '\n';
    }
}
