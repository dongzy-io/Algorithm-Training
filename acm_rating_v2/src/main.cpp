// 业务层验证程序：预览一场榜单的导入结果（不写入任何数据）
#include <iostream>
#include "service/service.h"
#ifdef _WIN32
#include <windows.h>
#endif
int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    try {
        string path = argc > 1 ? argv[1] : "sample/northeastcpc20th.srk.json";
        Import im = Service::parseSrk(path, "长春工业大学");
        std::cout << im.title << "  " << im.date << "  正式队伍 " << im.total << "，本校 " << im.teams.size() << " 支\n";
        const char* medal[] = {"铁","金","银","铜"};
        for (auto& t : im.teams) {
            std::cout << "\n#" << t.rank << " " << t.team << "  过题 " << Service::solved(t.probs)
                      << "  罚时 " << Service::penalty(t.probs) << "  " << medal[t.award] << "\n  队员:";
            for (auto& n : t.names) std::cout << " " << n;
            std::cout << "\n  题目:";
            for (auto& p : t.probs) {
                std::cout << " " << p.label << "(" << p.tries << "/";
                if (p.minute < 0) std::cout << "-"; else std::cout << p.minute;
                std::cout << (p.first ? " 首杀)" : ")");
            }
            std::cout << "\n";
        }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
