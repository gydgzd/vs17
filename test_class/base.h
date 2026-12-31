#pragma once
#include <iostream>

class Base {
public:
	Base() { memb = 0; level = 0; std::cout << "Base::Base()" << std::endl; }
	Base(int x) : memb(x) { level = 0; std::cout << "Base::Base(int)" << std::endl; }
	Base(int x, int y) : memb(x), level(y) { std::cout << "Base::Base(int, int)" << std::endl; }
	virtual int get();
	void set(int n);
private:
	int memb;

protected:
	int level;
};

class Base1 : public Base{
public:
	using Base::Base;  // inherit Base's constructors
	Base1() { b1 = 0; c1 = 0; std::cout << "Base1::Base1()" << std::endl; }
	// Because Base::get() is virtual, Base1::get() is also virtual, 
	// even though without the virtual keyword.
	int get(); 
	void set(int n);

private:
	int b1;

protected:
	int c1;
};

class Base2 : public Base {
public:
	virtual int get();
	virtual void set(int n);
	virtual int print();
private:
	int b2;

protected:
	int c2;
};