#pragma once
#include "QuestionBank.h"
#include <string>
#include <fstream>
using namespace std;

class User
{
private:
    string m_username;
    string m_password;
    QuestionBank m_myBank; //每个用户拥有独立题库
public:
    User(string name, string pwd);
    string getUserName()const;
    bool checkPwd(string inputPwd)const;

    //获取该用户题库引用
    QuestionBank& getBank() { return m_myBank; }

    //得到该用户存档文件名 user_用户名_save.txt
    string getSaveFileName()const;

    //保存用户自己的题库
    bool saveUserData();
    //加载用户自己的题库
    bool loadUserData();

    //用于排行榜
    double getAccuracy()const; //正确率
    double getTotalTime()const; //总耗时
    int getDoneNum()const; //已做题数
};
