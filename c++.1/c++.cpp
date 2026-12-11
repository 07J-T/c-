#include <iostream>
#include "QuestionBank.h"
#include "User.h"
#include <vector>
#include <algorithm>
#include <fstream>
#include <ctime>
using namespace std;

//全局已登录用户列表（用于排行榜展示）
vector<User*> g_onlineUsers;

//注册用户，写入users.txt
bool userRegister()
{
    string user, pwd;
    cout << "请输入注册用户名：";
    cin >> user;
    cout << "请输入密码：";
    cin >> pwd;
    //检查用户名是否已经存在
    ifstream fin("users.txt");
    string u, p;
    bool exist = false;
    while (fin >> u >> p)
    {
        if (u == user) {
            exist = true;
            break;
        }
    }
    fin.close();
    if (exist) {
        cout << "用户名已经存在，注册失败！\n";
        return false;
    }
    ofstream fout("users.txt", ios::app);
    fout << user << " " << pwd << endl;
    fout.close();
    cout << "注册成功！\n";
    return true;
}

//登录，成功返回new User*,失败nullptr
User* userLogin()
{
    string user, pwd;
    cout << "用户名："; cin >> user;
    cout << "密码："; cin >> pwd;
    ifstream fin("users.txt");
    string u, p;
    bool find = false;
    while (fin >> u >> p)
    {
        if (u == user && p == pwd) {
            find = true;
            break;
        }
    }
    fin.close();
    if (!find) {
        cout << "用户名或密码错误！登录失败\n";
        return nullptr;
    }
    User* pu = new User(user, pwd);
    pu->loadUserData(); //加载该用户历史做题记录
    g_onlineUsers.push_back(pu); //加入在线用户列表，用于排行榜
    cout << "欢迎 " << user << " 登录成功！已加载你的历史做题记录\n";
    return pu;
}

//注销当前用户
void userLogout(User*& curUser)
{
    if (curUser != nullptr)
    {
        curUser->saveUserData(); //注销前保存做题记录
        //从在线列表移除
        for (auto it = g_onlineUsers.begin(); it != g_onlineUsers.end(); ++it)
        {
            if (*it == curUser) {
                g_onlineUsers.erase(it);
                break;
            }
        }
        delete curUser;
        curUser = nullptr;
        cout << "注销成功，数据已保存！\n";
    }
}

//按正确率降序排序排行榜
// 读取全部注册用户，生成排行榜，不依赖在线列表
void showRankByAccuracy()
{
    vector<User*> allUserTemp;
    ifstream fin("users.txt");
    if (!fin.is_open())
    {
        cout << "暂无用户注册信息！\n";
        return;
    }
    string name, pwd;
    while (fin >> name >> pwd)
    {
        User* pu = new User(name, pwd);
        pu->loadUserData(); //加载该用户历史数据
        allUserTemp.push_back(pu);
    }
    fin.close();

    if (allUserTemp.empty())
    {
        cout << "暂无用户数据！\n";
        return;
    }
    //按正确率降序
    sort(allUserTemp.begin(), allUserTemp.end(), [](User* a, User* b) {
        return a->getAccuracy() > b->getAccuracy();
        });
    cout << "========【正确率排行榜】========\n";
    for (int i = 0; i < allUserTemp.size(); i++)
    {
        cout << i + 1 << "  " << allUserTemp[i]->getUserName()
            << " 已做题：" << allUserTemp[i]->getDoneNum()
            << " 正确率：" << allUserTemp[i]->getAccuracy() * 100 << "%\n";
    }
    //释放临时对象，避免内存泄漏
    for (auto p : allUserTemp) delete p;
}

void showRankByTime()
{
    vector<User*> allUserTemp;
    ifstream fin("users.txt");
    if (!fin.is_open())
    {
        cout << "暂无用户注册信息！\n";
        return;
    }
    string name, pwd;
    while (fin >> name >> pwd)
    {
        User* pu = new User(name, pwd);
        pu->loadUserData();
        allUserTemp.push_back(pu);
    }
    fin.close();

    if (allUserTemp.empty())
    {
        cout << "暂无用户数据！\n";
        return;
    }
    //总耗时升序，越少越靠前
    sort(allUserTemp.begin(), allUserTemp.end(), [](User* a, User* b) {
        return a->getTotalTime() < b->getTotalTime();
        });
    cout << "========【做题耗时排行榜（时间越少越靠前）】========\n";
    for (int i = 0; i < allUserTemp.size(); i++)
    {
        cout << i + 1 << "  " << allUserTemp[i]->getUserName()
            << " 已做题：" << allUserTemp[i]->getDoneNum()
            << " 总耗时：" << allUserTemp[i]->getTotalTime() << "秒\n";
    }
    //释放临时对象
    for (auto p : allUserTemp) delete p;
}


int main()
{
    User* currentUser = nullptr; //当前登录用户
    int op;
    while (true)
    {
        cout << "\n=====几何题库系统=====\n";
        if (currentUser == nullptr)
        {
            cout << "【未登录】\n";
            cout << "1 用户注册\n";
            cout << "2 用户登录\n";
            cout << "0 退出程序\n";
            cout << "输入选择：";
            cin >> op;
            if (op == 0) break;
            else if (op == 1) {
                userRegister();
            }
            else if (op == 2) {
                currentUser = userLogin();
            }
        }
        else
        {
            cout << "【已登录用户：" << currentUser->getUserName() << "】\n";
            cout << "1.批量生成题目（追加）\n";
            cout << "2.删除指定题号\n";
            cout << "3.开始答题（记录做题时间）\n";
            cout << "4.查看全部题目\n";
            cout << "5.对比两题得分\n";
            cout << "6.保存个人题库\n";
            cout << "7.重做全部题目\n";
            cout << "8.只重做错题\n";
            cout << "9.查看个人统计（正确率）\n";
            cout << "10.查看【正确率排行榜】\n";
            cout << "11.查看【做题耗时排行榜】\n";
            cout << "99.注销当前用户\n";
            cout << "0 退出程序\n";
            cout << "输入选择：";
            cin >> op;
            QuestionBank& bank = currentUser->getBank();
            if (op == 0) {
                currentUser->saveUserData();
                userLogout(currentUser);
                break;
            }
            else if (op == 1)
            {
                int n;
                cout << "输入新增题目数量："; cin >> n;
                while (n <= 0) { cout << "大于0！重新输入："; cin >> n; }
                bank.generateQuestions(n);
            }
            else if (op == 2)
            {
                int delId;
                cout << "输入删除题号："; cin >> delId;
                bank.deleteQuestion(delId);
            }
            else if (op == 3)
            {
                int total = bank.getQuestionCount();
                if (total <= 0) {
                    cout << "题库为空！\n"; continue;
                }
                cout << "\n====开始答题====\n";
                for (int i = 1; i <= total; i++)
                {
                    Shape* p = bank.getQuestionPtr(i);
                    if (p == nullptr || p->isAnswered()) continue;
                    bank.showQuestion(i);
                    clock_t startTime = clock(); //记录开始时间
                    double peri, area;
                    cout << "输入周长："; cin >> peri;
                    cout << "输入面积："; cin >> area;
                    clock_t endTime = clock();//结束时间
                    double costSec = (double)(endTime - startTime) / CLOCKS_PER_SEC;
                    bank.answerQuestion(i, peri, area, costSec);
                }
                cout << "\n答题结束\n";
                cout << "已完成：" << bank.getDoneCount() << "/" << bank.getQuestionCount() << endl;
                cout << "总得分：" << bank.getTotalScore() << " 平均分：" << bank.getAvgScore() << endl;
            }
            else if (op == 4)
            {
                bank.showAllQuestions();
            }
            else if (op == 5)
            {
                if (bank.getQuestionCount() < 2) { cout << "至少2道题目\n"; continue; }
                int id1, id2;
                cout << "题号1："; cin >> id1;
                cout << "题号2："; cin >> id2;
                Shape* p1 = bank.getQuestionPtr(id1);
                Shape* p2 = bank.getQuestionPtr(id2);
                if (!p1 || !p2) { cout << "题号不存在\n"; continue; }
                if (p1->isAnswered() && p2->isAnswered())
                {
                    if (*p1 > *p2) cout << id1 << "得分 > " << id2 << endl;
                    else if (*p1 < *p2) cout << id1 << "得分 < " << id2 << endl;
                    else cout << "得分相等\n";
                }
                else cout << "有题目未作答\n";
            }
            else if (op == 6)
            {
                if (currentUser->saveUserData()) {
                    cout << "个人题库保存成功\n";
                }
                else cout << "保存失败\n";
            }
            else if (op == 7)
            {
                bank.redoAll();
                cout << "全部题目重置\n";
            }
            else if (op == 8)
            {
                bank.redoWrongOnly();
            }
            else if (op == 9)
            {
                cout << "====个人统计信息====\n";
                cout << "已做题目数：" << bank.getDoneCount() << endl;
                cout << "完全做对题目：" << bank.getCorrectCount() << endl;
                cout << "正确率：" << bank.getAccuracyRate() * 100 << " %\n";
                cout << "总做题耗时：" << bank.getTotalSpendTime() << " 秒\n";
            }
            else if (op == 10)
            {
                showRankByAccuracy();
            }
            else if (op == 11)
            {
                showRankByTime();
            }
            else if (op == 99)
            {
                userLogout(currentUser);
            }
        }
    }
    cout << "程序退出\n";
    //释放所有在线用户
    for (auto p : g_onlineUsers) delete p;
    g_onlineUsers.clear();
    return 0;
}
