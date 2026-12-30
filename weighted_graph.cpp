#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

struct Graph {
    std::vector<char> vertices;
    std::vector<std::vector<int>> weights;
};

bool readInteger(const char* prompt, int& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cout << "输入无效，请输入整数。\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int findVertex(const Graph& graph, char value) {
    for (std::size_t i = 0; i < graph.vertices.size(); ++i) {
        if (graph.vertices[i] == value) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool createGraph(Graph& graph) {
    int vertexCount;
    int edgeCount;
    if (!readInteger("请输入顶点数：", vertexCount) ||
        !readInteger("请输入边数：", edgeCount)) {
        return false;
    }
    const long long maxEdges = static_cast<long long>(vertexCount) *
                               (static_cast<long long>(vertexCount) - 1) / 2;
    if (vertexCount <= 0 || edgeCount < 0 || edgeCount > maxEdges) {
        std::cout << "顶点数或边数不合法。\n";
        return false;
    }

    graph.vertices.resize(static_cast<std::size_t>(vertexCount));
    std::cout << "请依次输入顶点信息（单个字符）：\n";
    for (int i = 0; i < vertexCount; ++i) {
        std::cout << "顶点 " << i + 1 << "：";
        if (!(std::cin >> graph.vertices[static_cast<std::size_t>(i)])) {
            return false;
        }
        for (int previous = 0; previous < i; ++previous) {
            if (graph.vertices[static_cast<std::size_t>(previous)] == graph.vertices[static_cast<std::size_t>(i)]) {
                std::cout << "顶点信息不能重复。\n";
                return false;
            }
        }
    }

    const int infinity = std::numeric_limits<int>::max();
    graph.weights.assign(static_cast<std::size_t>(vertexCount),
                         std::vector<int>(static_cast<std::size_t>(vertexCount), infinity));

    std::cout << "请依次输入每条边的两个顶点及权值（例如 A B 20）：\n";
    for (int i = 0; i < edgeCount; ++i) {
        char from;
        char to;
        int weight;
        std::cout << "边 " << i + 1 << "：";
        if (!(std::cin >> from >> to >> weight)) {
            return false;
        }
        const int fromIndex = findVertex(graph, from);
        const int toIndex = findVertex(graph, to);
        if (fromIndex < 0 || toIndex < 0 || fromIndex == toIndex) {
            std::cout << "边的顶点无效，或不允许输入自环。\n";
            return false;
        }
        graph.weights[static_cast<std::size_t>(fromIndex)][static_cast<std::size_t>(toIndex)] = weight;
        graph.weights[static_cast<std::size_t>(toIndex)][static_cast<std::size_t>(fromIndex)] = weight;
    }
    return true;
}

void printAdjacencyMatrix(const Graph& graph, std::ostream& output) {
    const int infinity = std::numeric_limits<int>::max();
    output << "    ";
    for (char vertex : graph.vertices) {
        output << std::setw(5) << vertex;
    }
    output << '\n';

    for (std::size_t row = 0; row < graph.vertices.size(); ++row) {
        output << std::setw(4) << graph.vertices[row];
        for (std::size_t column = 0; column < graph.vertices.size(); ++column) {
            if (graph.weights[row][column] == infinity) {
                output << "  ∞  ";
            } else {
                output << std::setw(5) << graph.weights[row][column];
            }
        }
        output << '\n';
    }
}

void depthFirstVisit(const Graph& graph, std::size_t vertex, std::vector<bool>& visited,
                     std::ostream& output, bool& first) {
    visited[vertex] = true;
    if (!first) {
        output << ' ';
    }
    output << graph.vertices[vertex];
    first = false;

    const int infinity = std::numeric_limits<int>::max();
    for (std::size_t neighbor = 0; neighbor < graph.vertices.size(); ++neighbor) {
        if (graph.weights[vertex][neighbor] != infinity && !visited[neighbor]) {
            depthFirstVisit(graph, neighbor, visited, output, first);
        }
    }
}

void depthFirstTraversal(const Graph& graph, std::ostream& output) {
    std::vector<bool> visited(graph.vertices.size(), false);
    bool first = true;
    for (std::size_t vertex = 0; vertex < graph.vertices.size(); ++vertex) {
        if (!visited[vertex]) {
            depthFirstVisit(graph, vertex, visited, output, first);
        }
    }
}

void breadthFirstTraversal(const Graph& graph, std::ostream& output) {
    const int infinity = std::numeric_limits<int>::max();
    std::vector<bool> visited(graph.vertices.size(), false);
    std::queue<std::size_t> pending;
    bool first = true;

    for (std::size_t start = 0; start < graph.vertices.size(); ++start) {
        if (visited[start]) {
            continue;
        }
        visited[start] = true;
        pending.push(start);

        while (!pending.empty()) {
            const std::size_t vertex = pending.front();
            pending.pop();
            if (!first) {
                output << ' ';
            }
            output << graph.vertices[vertex];
            first = false;

            for (std::size_t neighbor = 0; neighbor < graph.vertices.size(); ++neighbor) {
                if (graph.weights[vertex][neighbor] != infinity && !visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
    }
}

int main() {
    Graph graph;
    if (!createGraph(graph)) {
        std::cerr << "创建无向网失败。\n";
        return 1;
    }

    std::cout << "\n邻接矩阵（∞ 表示无边）：\n";
    printAdjacencyMatrix(graph, std::cout);

    std::cout << "\n深度优先遍历：";
    depthFirstTraversal(graph, std::cout);
    std::cout << '\n';

    std::cout << "广度优先遍历：";
    breadthFirstTraversal(graph, std::cout);
    std::cout << '\n';
    return 0;
}
