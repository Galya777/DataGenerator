#pragma once
#include <iostream>
template <typename T>
class DataSource
{
public:

	DataSource() {
		this->data = new T[100];
	}

	 DataSource(size_t capacity) {
		 this->data = new T[capacity];
	}
	 virtual ~DataSource() {
		 delete[] this->data;
	 };

	//извличане на един елемент (ако има)
	virtual T& current()=0;
	//извличане накуп на определен брой елементи (ако има толкова)
	//ако няма, се извеждат колкото има 
	virtual T* sequence(int) = 0;
	//проверка дали има следващ елемент
	virtual bool hasNext() const = 0;

	virtual T& next() = 0;
	//възстановява началното състояние на източника
	virtual bool reset() = 0;

	//оператор, който връща един елемент
	virtual T operator()() = 0;
	//оператор, който извличаелементите в десния си аргумент
	virtual T operator>>(const T right) = 0;
	//оператор за преобразуване към bool. Истина, ако може да се генерират още елементи
	explicit operator bool() const {
		return this->hasNext();
	}


protected:
	T* data;
	int currElInd;
	T currentEl;
	size_t capacity;
	
	int min(int a, int b);
};

template<typename T>
inline int DataSource<T>::min(int a, int b)
{
	return a < b ? a : b;
}
