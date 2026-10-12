#include "Axm.h"
#include<iostream>
#include<math.h>
using namespace std;
Axm::Axm()
{
	m_id = 0;
	m_a = 3;
	m_b = 4;
	m_c = 5;
	m_area = 0;
	m_uarea = 0;
	m_perimeter = 0;
	m_uperimeter = 0;
}
Axm::Axm(int a, int b, int c)
{
	m_id = 0;
	m_a = a;
	m_b = b;
	m_c = c;
	m_area = 0;
	m_uarea = 0;
	m_perimeter = 0;
	m_uperimeter = 0;
}
Axm::Axm(int id,int a, int b, int c)
{
	m_id = id;
	m_a = a;
	m_b = b;
	m_c = c;
	m_area = 0;
	m_uarea = 0;
	m_perimeter = 0;
	m_uperimeter = 0;
}
void Axm::set(int a, int b, int c)
{
	m_a = a;
	m_b = b;
	m_c = c;
}
void Axm::setUperimeter(int uPeri) {
	m_uperimeter = uPeri;
}
void Axm::setUarea(float uArea) {
	m_uarea= uArea;
}
bool Axm::isAxm()
{
	if (m_a + m_b > m_c && m_a + m_c > m_b && m_b + m_c > m_a)
		return true;
	else
		return false;
}
int Axm::calperimper()
{
	m_perimeter = m_a + m_b + m_c;
	return m_perimeter;
}
float Axm::calarea()
{
	if (!isAxm()) {
		m_area = 0;
		return 0;
	}
	float p = (m_a + m_b + m_c) / 2.0f;
	m_area = sqrt(p * (p - m_a) * (p - m_b) * (p-m_c));
	return m_area;
}
bool Axm::isRight()
{
	if (!isAxm())
		return false;
	int aa = m_a * m_a;
	int bb = m_b * m_b;
	int cc = m_c * m_c;
	if (aa + bb == cc || aa + cc == bb || bb + cc == aa)
		return true;
	else
		return false;
}
void Axm::printAxm()
{
	cout << "三角形的三边分别为：" << m_a << "," << m_b << "," << m_c << endl;
	if (isAxm()) {
		cout << "该三角形成立" << endl;
		cout << "实际的周长=" << m_perimeter << "用户输入周长=" << m_uperimeter << endl;
		cout << "该三角形的面积为：" << calarea() << endl;
		if (isRight())
			cout << "该三角形是直角三角形" << endl;
		else
			cout << "该三角形不是直角三角形" << endl;
	}
	else
	{
		cout << "该三角形不成立" << endl;
	}
}
void Axm::flow()
{
	calperimper();
	calarea();
}