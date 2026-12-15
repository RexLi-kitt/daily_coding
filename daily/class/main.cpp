#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

// 一门课程占一个学期；先修课程必须在更早的学期开设。
struct Course {
    string id, name;
    int hours = 0, fixedTerm = 0;
    vector<string> prerequisiteIds;
    vector<int> prerequisites;
    vector<int> successors;  // 邻接表：由先修课指向后续课程
};

struct Problem {
    vector<int> quotas;
    vector<Course> courses;
};

int parseInt(const string& s, const string& description) {
    size_t used = 0;
    long long value;
    try { value = stoll(s, &used); }
    catch (...) { throw runtime_error(description + "必须是整数：" + s); }
    if (used != s.size() || value < 0 || value > 1000000)
        throw runtime_error(description + "不是合法的非负整数：" + s);
    return static_cast<int>(value);
}

Problem readProblem(const string& path) {
    ifstream input(path);
    if (!input) throw runtime_error("无法打开输入文件：" + path);
    Problem p;
    string line;
    int lineNo = 0;
    bool gotQuotas = false;
    while (getline(input, line)) {
        ++lineNo;
        if (lineNo == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) line.erase(0, 3);
        auto comment = line.find("//");
        if (comment != string::npos) line.erase(comment);
        istringstream in(line);
        vector<string> fields;
        string field;
        while (in >> field) fields.push_back(field);
        if (fields.empty()) continue;
        if (!gotQuotas) {
            for (const auto& f : fields) p.quotas.push_back(parseInt(f, "学期课程数"));
            gotQuotas = true;
        } else {
            if (fields.size() < 4)
                throw runtime_error("第 " + to_string(lineNo) + " 行至少需要编号、名称、周学时和指定学期");
            Course c;
            c.id = fields[0]; c.name = fields[1];
            c.hours = parseInt(fields[2], "周学时");
            c.fixedTerm = parseInt(fields[3], "指定学期");
            c.prerequisiteIds.assign(fields.begin() + 4, fields.end());
            p.courses.push_back(c);
        }
    }
    if (!gotQuotas) throw runtime_error("输入文件中缺少学期课程数");
    if (p.courses.empty()) throw runtime_error("输入文件中没有课程");
    long long total = accumulate(p.quotas.begin(), p.quotas.end(), 0LL);
    if (total != static_cast<long long>(p.courses.size()))
        throw runtime_error("各学期课程数之和为 " + to_string(total) + "，但课程总数为 " + to_string(p.courses.size()));
    unordered_map<string, int> index;
    vector<int> fixedCounts(p.quotas.size(), 0);
    for (int i = 0; i < static_cast<int>(p.courses.size()); ++i) {
        Course& c = p.courses[i];
        if (!index.emplace(c.id, i).second) throw runtime_error("课程编号重复：" + c.id);
        if (c.hours < 1 || c.hours > 50) throw runtime_error("课程 " + c.id + " 的周学时必须在 1 到 50 之间");
        if (c.fixedTerm > static_cast<int>(p.quotas.size())) throw runtime_error("课程 " + c.id + " 的指定学期超出范围");
        if (c.fixedTerm) ++fixedCounts[c.fixedTerm - 1];
    }
    for (size_t t = 0; t < p.quotas.size(); ++t)
        if (fixedCounts[t] > p.quotas[t]) throw runtime_error("第 " + to_string(t + 1) + " 学期的指定课程超过配额");
    for (int i = 0; i < static_cast<int>(p.courses.size()); ++i) {
        unordered_set<int> seen;
        for (const auto& id : p.courses[i].prerequisiteIds) {
            auto it = index.find(id);
            if (it == index.end()) throw runtime_error("课程 " + p.courses[i].id + " 的先修课不存在：" + id);
            int pre = it->second;
            if (!seen.insert(pre).second) throw runtime_error("课程 " + p.courses[i].id + " 的先修课重复：" + id);
            p.courses[i].prerequisites.push_back(pre);
            p.courses[pre].successors.push_back(i);
        }
    }
    // Kahn 拓扑排序：检测先修关系中是否有环。
    vector<int> indegree(p.courses.size());
    queue<int> q;
    for (int i = 0; i < static_cast<int>(p.courses.size()); ++i) {
        indegree[i] = static_cast<int>(p.courses[i].prerequisites.size());
        if (indegree[i] == 0) q.push(i);
    }
    int visited = 0;
    while (!q.empty()) {
        int v = q.front(); q.pop(); ++visited;
        for (int next : p.courses[v].successors) if (--indegree[next] == 0) q.push(next);
    }
    if (visited != static_cast<int>(p.courses.size())) throw runtime_error("先修关系存在环，无法进行拓扑排序");
    return p;
}

// 按学期枚举满足先修关系的课程组合。只有上学期及以前已排的课才算先修完成。
class Scheduler {
    const Problem& p;
    vector<int> assigned;  // 0 表示未安排，否则为学期号
    vector<vector<int>> result;

    bool arrangeTerm(int term) {
        if (term > static_cast<int>(p.quotas.size()))
            return all_of(assigned.begin(), assigned.end(), [](int t) { return t != 0; });
        vector<int> required, candidates;
        int hours = 0;
        for (int i = 0; i < static_cast<int>(p.courses.size()); ++i) {
            if (assigned[i]) continue;
            const Course& c = p.courses[i];
            if (c.fixedTerm && c.fixedTerm < term) return false;
            bool ready = true;
            for (int pre : c.prerequisites) if (assigned[pre] == 0) { ready = false; break; }
            if (c.fixedTerm == term) {
                if (!ready) return false;
                required.push_back(i);
                hours += c.hours;
            } else if (c.fixedTerm == 0 && ready) candidates.push_back(i);
        }
        int need = p.quotas[term - 1] - static_cast<int>(required.size());
        if (need < 0 || need > static_cast<int>(candidates.size()) || hours > 50) return false;
        vector<int> selected = required;
        // 在当前学期选择组合，失败后撤销并尝试其他组合。
        function<bool(int, int, int)> choose = [&](int start, int left, int usedHours) -> bool {
            if (left == 0) {
                for (int v : selected) assigned[v] = term;
                result[term - 1] = selected;
                if (arrangeTerm(term + 1)) return true;
                for (int v : selected) assigned[v] = 0;
                result[term - 1].clear();
                return false;
            }
            if (static_cast<int>(candidates.size()) - start < left) return false;
            for (int j = start; j <= static_cast<int>(candidates.size()) - left; ++j) {
                int v = candidates[j];
                if (usedHours + p.courses[v].hours > 50) continue;
                selected.push_back(v);
                if (choose(j + 1, left - 1, usedHours + p.courses[v].hours)) return true;
                selected.pop_back();
            }
            return false;
        };
        return choose(0, need, hours);
    }
public:
    explicit Scheduler(const Problem& problem) : p(problem), assigned(p.courses.size(), 0), result(p.quotas.size()) {}
    bool solve() { return arrangeTerm(1); }
    const vector<vector<int>>& getResult() const { return result; }
};

// 一周 5 天，每天 10 节。尽量先排三连堂、两连堂，剩余节次单独填入。
// 跨天与连堂是偏好而不是硬约束；只要总学时不超过 50，单节填充总能完成。
using Table = vector<vector<int>>;  // table[节次][星期]，-1 表示空闲
Table makeTable(const Problem& p, const vector<int>& termCourses) {
    Table table(10, vector<int>(5, -1));
    vector<int> order = termCourses;
    stable_sort(order.begin(), order.end(), [&](int a, int b) { return p.courses[a].hours > p.courses[b].hours; });
    const int starts3[] = {2, 7};
    const int starts2[] = {0, 5};
    for (int v : order) {
        int remaining = p.courses[v].hours;
        int preferredDay = 0;
        auto putBlock = [&](int length, const int* starts, int startCount) -> bool {
            for (int offset = 0; offset < 5; ++offset) {
                int day = (preferredDay + offset * 2) % 5;
                for (int s = 0; s < startCount; ++s) {
                    int start = starts[s];
                    bool free = true;
                    for (int k = 0; k < length; ++k) if (table[start + k][day] != -1) free = false;
                    if (free) {
                        for (int k = 0; k < length; ++k) table[start + k][day] = v;
                        preferredDay = (day + 2) % 5;
                        return true;
                    }
                }
            }
            return false;
        };
        while (remaining >= 3 && putBlock(3, starts3, 2)) remaining -= 3;
        while (remaining >= 2 && putBlock(2, starts2, 2)) remaining -= 2;
        // 任何剩余学时均可填到未占用的格子。
        for (int offset = 0; offset < 5 && remaining; ++offset) {
            int day = (preferredDay + offset * 2) % 5;
            for (int period = 0; period < 10 && remaining; ++period) {
                if (table[period][day] == -1) { table[period][day] = v; --remaining; }
            }
        }
        if (remaining) throw runtime_error("内部错误：课表格子不足");
    }
    return table;
}

void writeSchedule(const string& path, const Problem& p, const vector<vector<int>>& terms) {
    ofstream out(path);
    if (!out) throw runtime_error("无法创建输出文件：" + path);
    for (size_t t = 0; t < terms.size(); ++t) {
        Table table = makeTable(p, terms[t]);
        out << "第 " << t + 1 << " 学期课表\n";
        out << "本学期课程（编号 名称 周学时）：\n";
        for (int v : terms[t]) out << p.courses[v].id << ' ' << p.courses[v].name << ' ' << p.courses[v].hours << '\n';
        out << "节次\t星期一\t星期二\t星期三\t星期四\t星期五\n";
        for (int period = 0; period < 10; ++period) {
            out << "第" << period + 1 << "节";
            for (int day = 0; day < 5; ++day) {
                int v = table[period][day];
                out << '\t' << (v < 0 ? "--" : p.courses[v].id + ":" + p.courses[v].name);
            }
            out << '\n';
            if (period == 1 || period == 6) out << "课间休息\n";
            if (period == 4) out << "午间休息\n";
        }
        out << '\n';
    }
    if (!out) throw runtime_error("写入课表失败：" + path);
}

int main(int argc, char* argv[]) {
    if (argc > 3) {
        cerr << "用法：" << argv[0] << " [输入文件] [输出文件]\n";
        return 1;
    }
    string input = argc >= 2 ? argv[1] : "course_inf.txt";
    string output = argc >= 3 ? argv[2] : "curriculum_schedule.txt";
    if (input == output) { cerr << "输入文件和输出文件不能相同。\n"; return 1; }
    try {
        Problem problem = readProblem(input);
        Scheduler scheduler(problem);
        if (!scheduler.solve()) throw runtime_error("无法同时满足学期配额、指定学期、先修关系和每周 50 节课的限制");
        writeSchedule(output, problem, scheduler.getResult());
        cout << "排课成功，共 " << problem.courses.size() << " 门课程，" << problem.quotas.size() << " 个学期。\n课表已保存到：" << output << '\n';
        return 0;
    } catch (const exception& e) {
        cerr << "排课失败：" << e.what() << '\n';
        return 1;
    }
}
