#include "QuestionBank.h"
#include <iostream>
#include <string>

//构造：初始化题库名字，计数清零
QuestionBank::QuestionBank(std::string name)
{
    m_bankName = name;
    m_questionCount = 0;
    m_totalScore = 0;
    m_doneCount = 0;
}

//增加题目，满20道返回false
bool QuestionBank::addQuestion(Axm q)
{
    if (m_questionCount >= MAX_QUESTION)
    {
        std::cout << "题库已满，不能再加题目\n";
        return false;
    }
    m_questions[m_questionCount] = q;
    m_questionCount++;
    return true;
}

//删除题目 id是下标，从0开始
bool QuestionBank::delQuestion(int id)
{
    if (id < 0 || id >= m_questionCount)
    {
        std::cout << "题号非法\n";
        return false;
    }
    //后面的全部往前挪一位覆盖
    for (int i = id; i < m_questionCount - 1; i++)
    {
        m_questions[i] = m_questions[i + 1];
    }
    m_questionCount--;
    return true;
}

//查询打印题目 id下标0开始
bool QuestionBank::searchQuestion(int id)
{
    if (id < 0 || id >= m_questionCount)
    {
        std::cout << "找不到该题号\n";
        return false;
    }
    std::cout << "---找到第" << id << "号题目---\n";
    m_questions[id].printAxm();
    return true;
}

//录入用户答案判分
void QuestionBank::answerQuestion(int id, int userPeri, float userArea)
{
    if (id < 0 || id >= m_questionCount)
    {
        std::cout << "题号无效\n";
        return;
    }
    Axm& obj = m_questions[id];
    //设置用户输入的周长、面积（对应你类里m_uperimeter m_uarea）
    obj.setUperimeter(userPeri);
    obj.setUarea(userArea);

    //调用你Axm里面calperimper() calarea()拿标准答案
    int realPeri = obj.calperimper();
    float realArea = obj.calarea();

    m_doneCount++;
    //简单判分，两个都对得10分，部分对5分，错0分
    if (realPeri == userPeri && realArea == userArea)
    {
        m_totalScore += 10;
        std::cout << "回答正确，得10分\n";
    }
    else if (realPeri == userPeri || realArea == userArea)
    {
        m_totalScore += 5;
        std::cout << "部分正确，得5分\n";
    }
    else
    {
        std::cout << "全部错误，0分\n";
    }
}

//打印全部题目
void QuestionBank::showAllQuestion()
{
    std::cout << "====题库：" << m_bankName << " 总题数：" << m_questionCount << "====\n";
    for (int i = 0; i < m_questionCount; i++)
    {
        std::cout << "【题号" << i << "】\n";
        m_questions[i].printAxm();
    }
}

//求平均分
float QuestionBank::getAvgScore()
{
    if (m_doneCount == 0)
        return 0;
    return m_totalScore / m_doneCount;
}

std::string QuestionBank::getBankName()
{
    return m_bankName;
}