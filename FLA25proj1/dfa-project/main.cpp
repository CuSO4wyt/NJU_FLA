#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>
using namespace std;

static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static vector<string> parseSet(const string& line) {
    size_t pos = line.find('=');
    if (pos == string::npos) {
        return {};
    }
    string content = trim(line.substr(pos + 1));
    if (content.size() < 2 || content.front() != '{' || content.back() != '}') {
        return {};
    }
    string inside = content.substr(1, content.size() - 2);
    vector<string> result;
    size_t start = 0;
    while (start <= inside.size()) {
        size_t comma = inside.find(',', start);
        string part = comma == string::npos ? inside.substr(start) : inside.substr(start, comma - start);
        part = trim(part);
        if (!part.empty()) {
            result.push_back(part);
        }
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        return 1;
    }
    ifstream input(argv[1]);
    if (!input.is_open()) {
        return 1;
    }
    vector<string> states;
    vector<string> alphabet;
    string startStateName;
    vector<string> finalStateNames;
    vector<tuple<string, string, string>> rawTransitions;
    string line;
    while (getline(input, line)) {
        size_t commentPos = line.find(';');
        if (commentPos != string::npos) {
            line = line.substr(0, commentPos);
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        if (line.rfind("#Q", 0) == 0) {
            states = parseSet(line);
        } else if (line.rfind("#S", 0) == 0) {
            alphabet = parseSet(line);
        } else if (line.rfind("#q0", 0) == 0) {
            size_t pos = line.find('=');
            if (pos != string::npos) {
                startStateName = trim(line.substr(pos + 1));
            }
        } else if (line.rfind("#F", 0) == 0) {
            finalStateNames = parseSet(line);
        } else {
            istringstream iss(line);
            string from, symbol, to;
            if (iss >> from >> symbol >> to) {
                rawTransitions.emplace_back(from, symbol, to);
            }
        }
    }
    unordered_map<string, int> stateIndex;
    for (size_t i = 0; i < states.size(); ++i) {
        stateIndex[states[i]] = static_cast<int>(i);
    }
    unordered_map<string, int> symbolIndex;
    for (size_t i = 0; i < alphabet.size(); ++i) {
        symbolIndex[alphabet[i]] = static_cast<int>(i);
    }
    if (stateIndex.find(startStateName) == stateIndex.end()) {
        return 1;
    }
    int n = static_cast<int>(states.size());
    int m = static_cast<int>(alphabet.size());
    vector<vector<int>> transitions(n, vector<int>(m, -1));
    for (const auto& t : rawTransitions) {
        const string& from = get<0>(t);
        const string& symbol = get<1>(t);
        const string& to = get<2>(t);
        auto itFrom = stateIndex.find(from);
        auto itSymbol = symbolIndex.find(symbol);
        auto itTo = stateIndex.find(to);
        if (itFrom == stateIndex.end() || itSymbol == symbolIndex.end() || itTo == stateIndex.end()) {
            continue;
        }
        transitions[itFrom->second][itSymbol->second] = itTo->second;
    }
    vector<char> isFinal(n, 0);
    for (const string& name : finalStateNames) {
        auto it = stateIndex.find(name);
        if (it != stateIndex.end()) {
            isFinal[it->second] = 1;
        }
    }
    vector<char> reachable(n, 0);
    vector<int> stack;
    int startIndex = stateIndex[startStateName];
    stack.push_back(startIndex);
    reachable[startIndex] = 1;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int i = 0; i < m; ++i) {
            int u = transitions[v][i];
            if (u >= 0 && !reachable[u]) {
                reachable[u] = 1;
                stack.push_back(u);
            }
        }
    }
    vector<int> reachableStates;
    for (int i = 0; i < n; ++i) {
        if (reachable[i]) {
            reachableStates.push_back(i);
        }
    }
    if (reachableStates.empty()) {
        return 1;
    }
    vector<vector<int>> partitions;
    vector<int> finals;
    vector<int> nonFinals;
    for (int idx : reachableStates) {
        if (isFinal[idx]) {
            finals.push_back(idx);
        } else {
            nonFinals.push_back(idx);
        }
    }
    if (!finals.empty()) {
        partitions.push_back(finals);
    }
    if (!nonFinals.empty()) {
        partitions.push_back(nonFinals);
    }
    vector<int> partitionOf(n, -1);
    for (size_t i = 0; i < partitions.size(); ++i) {
        for (int state : partitions[i]) {
            partitionOf[state] = static_cast<int>(i);
        }
    }
    bool changed = true;
    while (changed) {
        changed = false;
        vector<vector<int>> newPartitions;
        for (const auto& block : partitions) {
            unordered_map<string, vector<int>> groups;
            vector<string> order;
            for (int state : block) {
                ostringstream keyStream;
                for (int i = 0; i < m; ++i) {
                    int dest = transitions[state][i];
                    if (i) {
                        keyStream << '#';
                    }
                    int destPartition = dest >= 0 ? partitionOf[dest] : -1;
                    keyStream << destPartition;
                }
                string key = keyStream.str();
                if (!groups.count(key)) {
                    order.push_back(key);
                }
                groups[key].push_back(state);
            }
            if (groups.size() == 1) {
                newPartitions.push_back(block);
                continue;
            }
            changed = true;
            vector<pair<int, vector<int>>> sortedGroups;
            for (const string& key : order) {
                const auto& vec = groups[key];
                int minIndex = *min_element(vec.begin(), vec.end());
                sortedGroups.push_back({minIndex, vec});
            }
            sort(sortedGroups.begin(), sortedGroups.end(), [](const auto& a, const auto& b) {
                return a.first < b.first;
            });
            for (auto& item : sortedGroups) {
                newPartitions.push_back(item.second);
            }
        }
        partitions = newPartitions;
        for (size_t i = 0; i < partitions.size(); ++i) {
            for (int state : partitions[i]) {
                partitionOf[state] = static_cast<int>(i);
            }
        }
    }
    vector<int> blockOrder(partitions.size());
    for (size_t i = 0; i < partitions.size(); ++i) {
        blockOrder[i] = static_cast<int>(i);
    }
    sort(blockOrder.begin(), blockOrder.end(), [&](int a, int b) {
        bool aStart = find(partitions[a].begin(), partitions[a].end(), startIndex) != partitions[a].end();
        bool bStart = find(partitions[b].begin(), partitions[b].end(), startIndex) != partitions[b].end();
        if (aStart != bStart) {
            return aStart;
        }
        int minA = *min_element(partitions[a].begin(), partitions[a].end());
        int minB = *min_element(partitions[b].begin(), partitions[b].end());
        return minA < minB;
    });
    vector<string> newStateNames(partitions.size());
    for (size_t i = 0; i < partitions.size(); ++i) {
        const auto& block = partitions[i];
        int representative = *min_element(block.begin(), block.end());
        newStateNames[i] = states[representative];
    }
    vector<string> orderedNames;
    vector<int> orderedBlocks;
    for (int id : blockOrder) {
        orderedBlocks.push_back(id);
        orderedNames.push_back(newStateNames[id]);
    }
    vector<string> finalNames;
    for (size_t idx = 0; idx < orderedBlocks.size(); ++idx) {
        int blockId = orderedBlocks[idx];
        bool isBlockFinal = false;
        for (int state : partitions[blockId]) {
            if (isFinal[state]) {
                isBlockFinal = true;
                break;
            }
        }
        if (isBlockFinal) {
            finalNames.push_back(orderedNames[idx]);
        }
    }
    ofstream output(argv[2]);
    if (!output.is_open()) {
        return 1;
    }
    auto joinItems = [](const vector<string>& items) {
        string result;
        for (size_t i = 0; i < items.size(); ++i) {
            if (i) {
                result += ", ";
            }
            result += items[i];
        }
        return result;
    };
    output << "#Q = {" << joinItems(orderedNames) << "}\n";
    output << "#S = {" << joinItems(alphabet) << "}\n";
    int startBlock = partitionOf[startIndex];
    output << "#q0 = " << newStateNames[startBlock] << "\n";
    output << "#F = {" << joinItems(finalNames) << "}\n";
    if (!orderedNames.empty()) {
        output << "\n";
    }
    for (size_t i = 0; i < orderedBlocks.size(); ++i) {
        int blockId = orderedBlocks[i];
        const string& fromName = orderedNames[i];
        for (int j = 0; j < m; ++j) {
            int dest = transitions[partitions[blockId][0]][j];
            int destBlock = dest >= 0 ? partitionOf[dest] : -1;
            if (destBlock < 0) {
                continue;
            }
            output << fromName << ' ' << alphabet[j] << ' ' << newStateNames[destBlock] << "\n";
        }
    }
    return 0;
}