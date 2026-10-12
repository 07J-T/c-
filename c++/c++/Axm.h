#pragma once
class Axm
{
public:
	Axm();
	Axm(int a, int b, int c);
	Axm(int id,int a, int b, int c);
	void set(int a, int b, int c);
	void setUperimeter(int uPeri);
	void setUarea(float uArea);
	void printAxm();
	bool isAxm();
	int calperimper();
	float calarea();
	bool isRight();
	void flow();
	inline float getArea() { return m_area; }
	inline float getUarea() { return m_uarea; }
	inline float getPerimeter() { return m_perimeter; }
	inline float getUperimeter() { return m_uperimeter; }
	inline float getID() { return m_id; }
private:
	float m_area;
	float m_uarea;
	int m_a;
	int m_b;
	int m_c;
	int m_perimeter;
	int m_uperimeter;
	int m_id;
};

