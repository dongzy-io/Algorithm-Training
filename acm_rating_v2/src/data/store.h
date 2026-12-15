#pragma once
#include <filesystem>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using std::string;
using Row=std::vector<string>;

struct Major   { string id, name, college; };
struct Member  { string id, name, majorId; int grade = 0; bool retired = false; };
struct Series  { string id, name, level; bool team = false; };
struct Contest { string id, seriesId, name, date; int total = 0, problems = 0; };
struct Entry   { string id, contestId, team, coach; int rank = 0, award = 0; };   // 0铁 1金 2银 3铜
struct EntryMember { string entryId, memberId, majorId; };                        // majorId：参赛时专业
struct Problem { string entryId, label; int tries = 0, minute = -1; bool first = false; }; // minute<0 未通过
struct Cheat   { string contestId, memberId, by, date, url; };
struct User    { string id, name, role, hash; bool mustChange = true; };
struct Comment { string id, contestId, problem, userId, time, text; };
struct Star    { string from, to; };

struct Store{
    string dir="data";
    std::map<string,int> levels;                 // 级别 -> 级别分
    std::map<string,Major> majors; std::map<string,Member> members; std::map<string,Series> series;
    std::map<string,Contest> contests; std::map<string,Entry> entries; std::map<string,User> users;
    std::vector<EntryMember> entryMembers; std::vector<Problem> problems; std::vector<Cheat> cheats;
    std::vector<Comment> comments; std::vector<Star> stars;
    std::vector<Row> read(const string& table, size_t cols) const{
        std::vector<Row> rows; std::ifstream in(dir + "/" + table + ".csv"); string s;
        std::getline(in, s);
        while(std::getline(in, s)){
            if(s.empty()||s=="\r") 
                continue;
            Row r(1); bool q=false;
            for(size_t i=0; i<s.size(); i++){
                char c=s[i];
                if(q){ if(c!='"') r.back() += c; else if (i+1 < s.size() && s[i+1] == '"') r.back() += s[++i]; else q = false; }
                else if (c == '"') q = true; else if (c == ',') r.emplace_back(); else if (c != '\r') r.back() += c;
            }
            if (r.size() != cols) throw std::runtime_error(table + ".csv 数据损坏: " + s);
            rows.push_back(r);
        }
        return rows;
    }
    void write(const string& table, const string& header, const std::vector<Row>& rows) const {
        string path = dir + "/" + table + ".csv", tmp = path + ".tmp";
        {   std::ofstream out(tmp); out << header << '\n';
            for (auto& row : rows) {
                for (size_t i = 0; i < row.size(); i++) {
                    if (i) out << ',';
                    if (row[i].find_first_of(",\"\r\n") == string::npos) { out << row[i]; continue; }
                    out << '"';
                    for (char c : row[i]) { if (c == '"') out << '"'; out << (c=='\n'||c=='\r' ? ' ' : c); }
                    out << '"';
                }
                out << '\n';
            }
            out.flush(); if (!out) throw std::runtime_error("写入失败 " + tmp);
        }
        std::filesystem::rename(tmp, path);
    }
    static string S(int v) { return std::to_string(v); }
    static int I(const string& v) { return std::stoi(v); }

    void load() {
        std::filesystem::create_directories(dir);
        for (auto& r : read("levels",2))   levels[r[0]] = I(r[1]);
        if (levels.empty()) levels = {{"校赛",100},{"国赛",200},{"省赛",300},{"邀请赛",400},{"区域赛",600}};
        for (auto& r : read("majors",3))   majors[r[0]] = {r[0],r[1],r[2]};
        for (auto& r : read("members",5))  members[r[0]] = {r[0],r[1],r[2],I(r[3]),r[4]=="1"};
        for (auto& r : read("series",4))   series[r[0]] = {r[0],r[1],r[2],r[3]=="1"};
        for (auto& r : read("contests",6)) contests[r[0]] = {r[0],r[1],r[2],r[3],I(r[4]),I(r[5])};
        for (auto& r : read("entries",6))  entries[r[0]] = {r[0],r[1],r[2],r[3],I(r[4]),I(r[5])};
        for (auto& r : read("entry_members",3)) entryMembers.push_back({r[0],r[1],r[2]});
        for (auto& r : read("problems",5)) problems.push_back({r[0],r[1],I(r[2]),I(r[3]),r[4]=="1"});
        for (auto& r : read("cheats",5))   cheats.push_back({r[0],r[1],r[2],r[3],r[4]});
        for (auto& r : read("users",5))    users[r[0]] = {r[0],r[1],r[2],r[3],r[4]=="1"};
        for (auto& r : read("comments",6)) comments.push_back({r[0],r[1],r[2],r[3],r[4],r[5]});
        for (auto& r : read("stars",2))    stars.push_back({r[0],r[1]});
    }
    void save() const {
        std::vector<Row> t;
        auto flush = [&](const string& n, const string& h) { write(n, h, t); t.clear(); };
        for (auto& [k,v] : levels) t.push_back({k,S(v)});                                   flush("levels","级别,级别分");
        for (auto& [k,x] : majors) t.push_back({x.id,x.name,x.college});                    flush("majors","专业代码,专业,学院");
        for (auto& [k,x] : members) t.push_back({x.id,x.name,x.majorId,S(x.grade),x.retired?"1":"0"}); flush("members","学号,姓名,专业代码,年级,退役");
        for (auto& [k,x] : series) t.push_back({x.id,x.name,x.level,x.team?"1":"0"});       flush("series","系列号,名称,级别,团队赛");
        for (auto& [k,x] : contests) t.push_back({x.id,x.seriesId,x.name,x.date,S(x.total),S(x.problems)}); flush("contests","比赛号,系列号,名称,日期,总数,题数");
        for (auto& [k,x] : entries) t.push_back({x.id,x.contestId,x.team,x.coach,S(x.rank),S(x.award)});    flush("entries","参赛号,比赛号,队名,教练,名次,奖项");
        for (auto& x : entryMembers) t.push_back({x.entryId,x.memberId,x.majorId});         flush("entry_members","参赛号,学号,当时专业");
        for (auto& x : problems) t.push_back({x.entryId,x.label,S(x.tries),S(x.minute),x.first?"1":"0"});   flush("problems","参赛号,题号,提交次数,通过分钟,首杀");
        for (auto& x : cheats) t.push_back({x.contestId,x.memberId,x.by,x.date,x.url});     flush("cheats","比赛号,学号,通报单位,日期,链接");
        for (auto& [k,x] : users) t.push_back({x.id,x.name,x.role,x.hash,x.mustChange?"1":"0"}); flush("users","账号,姓名,角色,密码哈希,需改密码");
        for (auto& x : comments) t.push_back({x.id,x.contestId,x.problem,x.userId,x.time,x.text}); flush("comments","编号,比赛号,题号,账号,时间,内容");
        for (auto& x : stars) t.push_back({x.from,x.to});                                   flush("stars","点星人,被点人");
    }
};
