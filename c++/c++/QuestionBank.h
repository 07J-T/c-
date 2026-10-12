#pragma once
#include "Axm.h"
#include <string>
#define MAX_QUESTION 20   // 题库最大题目数量

// 题库管理类，管理多条三角形题目，完成增删、答题、统计分数
class QuestionBank
{
private:
	Axm m_questions[MAX_QUESTION];  // 存放三角形题目对象数组
	std::string m_bankName;         // 题库名称
	int m_questionCount;             // 当前题库有效题目数
	float m_totalScore;              // 答题累计总分
	int m_doneCount;                 // 已答题的数量
public:
	// 构造函数，初始化题库，传入题库名称
	QuestionBank(std::string name);

	// 添加一道题目，成功返回true；题库满返回false
	bool addQuestion(Axm q);

	// 根据题号删除题目，成功返回true，失败返回false
	bool delQuestion(int id);

	// 用户答题：传入题号、用户输入的周长、面积
	void answerQuestion(int id, int userPeri, float userArea);

	// 输出显示题库中所有题目
	void showAllQuestion();

	// 获取答题平均分
	float getAvgScore();

	// 查找指定题号，存在返回true，不存在返回false
	bool searchQuestion(int id);

	// 获取题库名称
	std::string getBankName();
};
