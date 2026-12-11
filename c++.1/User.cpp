#include "User.h"
#include <iostream>
User::User(string name, string pwd)
    :m_username(name), m_password(pwd), m_myBank(name + "的个人题库")
{
}

string User::getUserName()const
{
    return m_username;
}
bool User::checkPwd(string inputPwd)const
{
    return inputPwd == m_password;
}

string User::getSaveFileName()const
{
    return "user_" + m_username + "_save.txt";
}

bool User::saveUserData()
{
    return m_myBank.saveToFile(getSaveFileName());
}
bool User::loadUserData()
{
    return m_myBank.loadFromFile(getSaveFileName());
}

double User::getAccuracy()const
{
    return m_myBank.getAccuracyRate();
}
double User::getTotalTime()const
{
    return m_myBank.getTotalSpendTime();
}
int User::getDoneNum()const
{
    return m_myBank.getDoneCount();
}
