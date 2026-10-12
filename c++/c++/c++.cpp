#include<iostream>
#include<string>
#include"Axm.h"
#include"QuestionBank.h"
using namespace std;
int main() {
	Axm t1;
	t1.flow();
	t1.printAxm();
	cout<<"----------"<<endl;
	Axm t2(3, 4, 5);
	t2.flow();
	t2.printAxm();
	cout<<"----------"<<endl;
	t2.set(5, 12, 13);
	t2.flow();
	t2.printAxm();
	cout << "-----------题库系统测试=========" << endl;
	QuestionBank bank("三角形几何题库");
    //2. 创建三角形题目（带题号）
    Axm q1(1, 3, 4, 5);
    Axm q2(2, 5, 12, 13);
    Axm q3(3, 6, 8, 10);
    //3. 添加题目进题库
    bank.addQuestion(q1);
    bank.addQuestion(q2);
    bank.addQuestion(q3);
    //4. 展示全部题目
    bank.showAllQuestion();
    //5. 用户答题：题号1，输入周长12，面积6
    bank.answerQuestion(1, 12, 6);
    //题号2，故意答错
    bank.answerQuestion(2, 30, 20);
    //6. 查询题号3
    bank.searchQuestion(3);
    //7. 删除题号3
    bank.delQuestion(3);
    //8. 查看平均分
    cout << "\n本次答题平均分：" << bank.getAvgScore() << endl;
	return 0;
}