#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "graph.hpp"

namespace {

struct Edge {
    int u;
    int v;
    int weight;
};

struct Map {
    mystl::graph graph;
    mystl::vector<std::string> ids;
    mystl::vector<std::string> names;
    mystl::vector<Edge> edges;

    Map() : graph(0) {}

    int find_index(const std::string& id) const {
        for (mystl::size_type i = 0; i < ids.size(); ++i) {
            if (ids[i] == id) return static_cast<int>(i);
        }
        return -1;
    }
};

bool read_map(const std::string& path, Map& map, std::string& error) {
    std::ifstream input(path.c_str());
    if (!input) {
        error = "无法打开地图文件: " + path;
        return false;
    }
    int n = 0;
    int m = 0;
    if (!(input >> n >> m) || n <= 0 || m < 0) {
        error = "地图头部格式错误";
        return false;
    }
    map = Map();
    map.graph = mystl::graph(static_cast<mystl::size_type>(n));
    map.ids.reserve(static_cast<mystl::size_type>(n));
    map.names.reserve(static_cast<mystl::size_type>(n));
    for (int i = 0; i < n; ++i) {
        std::string id;
        std::string name;
        if (!(input >> id >> name)) {
            error = "地点信息不足";
            return false;
        }
        if (map.find_index(id) >= 0) {
            error = "地点编号重复: " + id;
            return false;
        }
        map.ids.push_back(id);
        map.names.push_back(name);
    }
    map.edges.reserve(static_cast<mystl::size_type>(m));
    for (int i = 0; i < m; ++i) {
        std::string from;
        std::string to;
        int weight = 0;
        if (!(input >> from >> to >> weight) || weight <= 0) {
            error = "道路信息格式错误";
            return false;
        }
        int u = map.find_index(from);
        int v = map.find_index(to);
        if (u < 0 || v < 0) {
            error = "道路端点不存在: " + from + " " + to;
            return false;
        }
        if (u == v) {
            error = "道路不能连接同一地点: " + from;
            return false;
        }
        map.graph.add_edge(static_cast<mystl::size_type>(u),
                           static_cast<mystl::size_type>(v), weight);
        Edge edge;
        edge.u = u;
        edge.v = v;
        edge.weight = weight;
        map.edges.push_back(edge);
    }
    return true;
}

void print_route(const Map& map, const mystl::vector<mystl::size_type>& path,
                 long long distance) {
    for (mystl::size_type i = 0; i < path.size(); ++i) {
        if (i) std::cout << " → ";
        std::cout << map.ids[path[i]] << ' ' << map.names[path[i]];
    }
    std::cout << '\n';
    std::cout << (path.size() > 0 ? path.size() - 1 : 0) << " 段, " << distance << " 米\n";
}

bool parse_vertex(const Map& map, const std::string& id, int& index, std::string& error) {
    index = map.find_index(id);
    if (index < 0) {
        error = "无效的地点编号: " + id;
        return false;
    }
    return true;
}

bool path_distance(const Map& map, const mystl::vector<mystl::size_type>& path,
                   long long& distance) {
    distance = 0;
    for (mystl::size_type i = 1; i < path.size(); ++i) {
        if (!map.graph.has_edge(path[i - 1], path[i])) return false;
        distance += map.graph.weight(path[i - 1], path[i]);
    }
    return true;
}

bool concatenate_path(const mystl::vector<mystl::size_type>& first,
                      const mystl::vector<mystl::size_type>& second,
                      mystl::vector<mystl::size_type>& result) {
    result.clear();
    if (first.empty()) {
        result = second;
        return true;
    }
    result = first;
    if (second.empty()) return true;
    if (first[first.size() - 1] != second[0]) return false;
    for (mystl::size_type i = 1; i < second.size(); ++i) result.push_back(second[i]);
    return true;
}

void process_command(Map& map, const std::string& line) {
    std::istringstream parser(line);
    std::string command;
    if (!(parser >> command)) return;
    if (command == "bfs") {
        std::string from;
        std::string to;
        if (!(parser >> from >> to)) {
            std::cout << "用法错误: bfs <起点> <终点>\n";
            return;
        }
        int u = -1;
        int v = -1;
        std::string error;
        if (!parse_vertex(map, from, u, error) || !parse_vertex(map, to, v, error)) {
            std::cout << "错误: " << error << '\n';
            return;
        }
        mystl::vector<mystl::size_type> path;
        if (!map.graph.bfs_path(static_cast<mystl::size_type>(u),
                                static_cast<mystl::size_type>(v), path)) {
            std::cout << "错误: 终点不可达\n";
            return;
        }
        long long distance = 0;
        if (!path_distance(map, path, distance)) {
            std::cout << "错误: 路径中包含不可通行道路\n";
            return;
        }
        print_route(map, path, distance);
        return;
    }
    if (command == "distance") {
        std::string from;
        std::string to;
        std::string via;
        if (!(parser >> from >> to)) {
            std::cout << "用法错误: distance <起点> <终点> [经停点]\n";
            return;
        }
        parser >> via;
        int u = -1;
        int v = -1;
        std::string error;
        if (!parse_vertex(map, from, u, error) || !parse_vertex(map, to, v, error)) {
            std::cout << "错误: " << error << '\n';
            return;
        }
        mystl::vector<mystl::size_type> path;
        long long total = 0;
        if (via.empty()) {
            if (!map.graph.dijkstra_path(static_cast<mystl::size_type>(u),
                                         static_cast<mystl::size_type>(v), path, total)) {
                std::cout << "错误: 终点不可达\n";
                return;
            }
            print_route(map, path, total);
            return;
        }
        int middle = -1;
        if (!parse_vertex(map, via, middle, error)) {
            std::cout << "错误: " << error << '\n';
            return;
        }
        mystl::vector<mystl::size_type> first_path;
        mystl::vector<mystl::size_type> second_path;
        long long first_distance = 0;
        long long second_distance = 0;
        if (!map.graph.dijkstra_path(static_cast<mystl::size_type>(u),
                                     static_cast<mystl::size_type>(middle), first_path,
                                     first_distance) ||
            !map.graph.dijkstra_path(static_cast<mystl::size_type>(middle),
                                     static_cast<mystl::size_type>(v), second_path,
                                     second_distance)) {
            std::cout << "错误: 终点不可达\n";
            return;
        }
        mystl::vector<mystl::size_type> combined;
        if (!concatenate_path(first_path, second_path, combined)) {
            std::cout << "错误: 经停路径拼接失败\n";
            return;
        }
        print_route(map, combined, first_distance + second_distance);
        return;
    }
    if (command == "close" || command == "open") {
        std::string from;
        std::string to;
        if (!(parser >> from >> to)) {
            std::cout << "用法错误: " << command << " <端点1> <端点2>\n";
            return;
        }
        int u = -1;
        int v = -1;
        std::string error;
        if (!parse_vertex(map, from, u, error) || !parse_vertex(map, to, v, error)) {
            std::cout << "错误: " << error << '\n';
            return;
        }
        if (command == "close") {
            if (!map.graph.has_edge(static_cast<mystl::size_type>(u),
                                    static_cast<mystl::size_type>(v))) {
                std::cout << "错误: 道路不存在或已关闭\n";
                return;
            }
            map.graph.remove_edge(static_cast<mystl::size_type>(u),
                                  static_cast<mystl::size_type>(v));
            std::cout << "已封闭道路 " << from << "-" << to << '\n';
            return;
        }
        if (map.graph.has_edge(static_cast<mystl::size_type>(u),
                               static_cast<mystl::size_type>(v))) {
            std::cout << "错误: 道路已处于通行状态\n";
            return;
        }
        bool found = false;
        int weight = 0;
        for (mystl::size_type i = 0; i < map.edges.size(); ++i) {
            const Edge& edge = map.edges[i];
            if ((edge.u == u && edge.v == v) || (edge.u == v && edge.v == u)) {
                found = true;
                weight = edge.weight;
                break;
            }
        }
        if (!found) {
            std::cout << "错误: 地图中没有该道路\n";
            return;
        }
        map.graph.add_edge(static_cast<mystl::size_type>(u),
                           static_cast<mystl::size_type>(v), weight);
        std::cout << "已恢复道路 " << from << "-" << to << '\n';
        return;
    }
    std::cout << "未知命令: " << command << '\n';
}

int run_queries(Map& map, const std::string& query_path) {
    if (!query_path.empty()) {
        std::ifstream input(query_path.c_str());
        if (!input) {
            std::cerr << "无法打开查询文件: " << query_path << '\n';
            return 1;
        }
        std::string line;
        while (std::getline(input, line)) process_command(map, line);
        return 0;
    }
    std::string line;
    while (std::getline(std::cin, line)) process_command(map, line);
    return 0;
}

int run_demo() {
    Map map;
    std::string error;
    if (!read_map("exp/exp3/data/campus_map.txt", map, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    const char* lines[] = {
        "bfs 01 08",
        "distance 01 08",
        "distance 01 08 02",
        "close 09 30",
        "distance 01 08",
        "open 09 30",
        "distance 01 08",
        "distance 02 02",
        "distance 99 08",
        "distance 01 08 99"
    };
    for (const char* line : lines) process_command(map, line);
    return 0;
}

int run_unreachable() {
    Map map;
    std::string error;
    if (!read_map("exp/exp3/data/campus_map_unreachable.txt", map, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    process_command(map, "bfs 01 15");
    process_command(map, "distance 01 15");
    process_command(map, "bfs 02 02");
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 1 || std::string(argv[1]) == "demo") {
        return run_demo();
    }
    if (std::string(argv[1]) == "unreachable") {
        return run_unreachable();
    }
    Map map;
    std::string error;
    if (!read_map(argv[1], map, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    std::string query_path = argc >= 3 ? argv[2] : "";
    return run_queries(map, query_path);
}
