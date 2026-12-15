#pragma once
#include <algorithm>
#include <cmath>
#include <set>
#include "../data/store.h"
#include "../../third_party/json.hpp"

struct TeamDraft { string team; std::vector<string> names; int rank = 0, award = 0; std::vector<Problem> probs; };
struct Import { string title, date; int total = 0, problems = 0; bool awardKnown = false; std::vector<TeamDraft> teams; };

struct Service {
    Store db;
    template<class M> static string nextId(const M& m) { int n = 0; for (auto& [k,v] : m) n = std::max(n, std::stoi(k)); return std::to_string(n + 1); }
    static int solved(const std::vector<Problem>& p) { int n = 0; for (auto& x : p) n += x.minute >= 0; return n; }
    static int penalty(const std::vector<Problem>& p) { int n = 0; for (auto& x : p) if (x.minute >= 0) n += x.minute + 20 * (x.tries - 1); return n; }

    std::vector<string> findByName(const string& name) const {    // 导入时匹配选手，可能重名
        std::vector<string> a; for (auto& [id,m] : db.members) if (m.name == name) a.push_back(id); return a;
    }
    void addMember(const Member& m) {
        if (m.id.empty() || m.name.empty() || !db.majors.count(m.majorId)) throw std::runtime_error("选手信息不完整");
        db.members[m.id] = m;
    }
    // 录入一个参赛单位：个人赛 1 人，团队赛多人；一支队的成绩只存一次
    string addEntry(Entry e, const std::vector<string>& ids, std::vector<Problem> probs = {}) {
        const Contest& c = db.contests.at(e.contestId);
        bool team = db.series.at(c.seriesId).team;
        if (ids.empty() || (!team && ids.size() != 1)) throw std::runtime_error("参赛人数不对");
        if (e.rank < 1 || e.rank > c.total || e.award < 0 || e.award > 3) throw std::runtime_error("名次或奖项超出范围");
        std::set<string> seen;
        for (auto& id : ids) {
            db.members.at(id);
            if (!seen.insert(id).second) throw std::runtime_error("队员重复");
            for (auto& x : db.entryMembers)
                if (x.memberId == id && db.entries.at(x.entryId).contestId == c.id) throw std::runtime_error(id + " 本场已录入");
        }
        e.id = nextId(db.entries); db.entries[e.id] = e;
        for (auto& id : ids) db.entryMembers.push_back({e.id, id, db.members.at(id).majorId});
        for (auto& p : probs) { p.entryId = e.id; db.problems.push_back(p); }
        return e.id;
    }
    bool cheated(const string& contestId, const string& memberId) const {
        for (auto& x : db.cheats) if (x.contestId == contestId && x.memberId == memberId) return true;
        return false;
    }
    double score(const Entry& e, const string& memberId) const {
        if (cheated(e.contestId, memberId)) return 0;
        const Contest& c = db.contests.at(e.contestId);
        const double coef[] = {0.1, 1.0, 0.7, 0.5};
        double p = c.total > 1 ? double(c.total - e.rank) / (c.total - 1) : 1.0;
        return db.levels.at(db.series.at(c.seriesId).level) * (0.7 * coef[e.award] + 0.3 * p);
    }
    static int season(const string& date) { int y = std::stoi(date.substr(0,4)); return std::stoi(date.substr(5,2)) >= 9 ? y : y - 1; }
    // 选手 -> 学年 -> 学年分（每个赛事系列只取最好）
    std::map<string,std::map<int,double>> seasonScores() const {
        std::map<std::pair<string,int>, std::map<string,double>> best;
        for (auto& x : db.entryMembers) {
            const Entry& e = db.entries.at(x.entryId); const Contest& c = db.contests.at(e.contestId);
            double& b = best[{x.memberId, season(c.date)}][c.seriesId]; b = std::max(b, score(e, x.memberId));
        }
        std::map<string,std::map<int,double>> res;
        for (auto& [k,m] : best) for (auto& [s,v] : m) res[k.first][k.second] += v;
        return res;
    }
    static double live(std::map<int,double> s, int y) { return s[y] + 0.3 * s[y-1]; }

    // 解析 RankLand 的 srk 文件，只取本校队伍；名次在正式队伍中计算
    static Import parseSrk(const string& path, const string& school) {
        using J = nlohmann::json;
        std::ifstream in(path); J d = J::parse(in);
        auto text = [](const J& v) { return v.is_string() ? v.get<string>() : v.value("zh-CN", v.value("fallback", string())); };
        auto minutes = [](const J& t) { double v = t[0]; string u = t[1];
            return int(u=="ms" ? v/60000 : u=="s" ? v/60 : u=="h" ? v*60 : u=="d" ? v*1440 : v); };
        auto official = [](const J& r) { return r["user"].value("official", true); };
        auto key = [&](const J& r) { return std::make_pair(-r["score"].value("value", 0), r["score"].contains("time") ? minutes(r["score"]["time"]) : 0); };
        Import im;
        im.title = text(d["contest"]["title"]); im.date = d["contest"].value("startAt", string()).substr(0,10);
        im.problems = d["problems"].size();
        std::vector<std::pair<int,int>> keys;
        for (auto& r : d["rows"]) if (official(r)) keys.push_back(key(r));
        std::sort(keys.begin(), keys.end()); im.total = keys.size();
        std::vector<int> count;                       // 金银铜数量（仅支持按数量设奖）
        if (d.contains("series") && !d["series"].empty()) {
            J v = d["series"][0].value("/rule/options/count/value"_json_pointer, J());
            if (v.is_array()) count = v.get<std::vector<int>>();
        }
        im.awardKnown = count.size() == 3;
        for (auto& r : d["rows"]) {
            const J& u = r["user"];
            if (!official(r) || !u.contains("organization") || text(u["organization"]) != school) continue;
            TeamDraft t; t.team = text(u["name"]);
            for (auto& m : u.value("teamMembers", J::array())) t.names.push_back(text(m["name"]));
            t.rank = std::lower_bound(keys.begin(), keys.end(), key(r)) - keys.begin() + 1;
            if (im.awardKnown && r["score"].value("value", 0) > 0)
                t.award = t.rank <= count[0] ? 1 : t.rank <= count[0]+count[1] ? 2 : t.rank <= count[0]+count[1]+count[2] ? 3 : 0;
            for (size_t i = 0; i < r["statuses"].size(); i++) {
                const J& s = r["statuses"][i];
                if (!s.contains("result") || s["result"].is_null()) continue;
                string res = s["result"]; bool ok = res == "AC" || res == "FB";
                string label = d["problems"][i].value("alias", string(1, char('A' + i)));
                t.probs.push_back({"", label, s.value("tries", 0), ok ? minutes(s["time"]) : -1, res == "FB"});
            }
            im.teams.push_back(t);
        }
        return im;
    }
};
