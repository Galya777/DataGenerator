#pragma once
#include "DataSource.h"
template <typename T>
class ArrayDataSource :public DataSource<T>
{
public:
	ArrayDataSource(T* data, int capacity);
	virtual T& current() override;
	virtual T* sequence(int) override;
	virtual bool hasNext() const override;

	virtual T& next() override;
	virtual bool reset() override;
	virtual T operator()() override;
	virtual T operator>>(const T right) override;

	
	const ArrayDataSource<T>& operator+(const T& el) const;
	ArrayDataSource<T>& operator+=(T el);
	ArrayDataSource<T>& operator--();
	ArrayDataSource<T>& operator--(int num);

	~ArrayDataSource();
private:

};


template<typename T>
inline ArrayDataSource<T>::ArrayDataSource(T* data, int capacity):DataSource<T>()
{
	this->capacity = capacity;
	this->currElInd = 0;
	this->currentEl = data[0];
	for (size_t i = 0; i < capacity; i++)
	{
		this->data[i] = data[i];
	}
}

template<typename T>
inline T& ArrayDataSource<T>::current()
{
	if (this->capacity <= this->currElInd) {
		throw std::out_of_range("No more elements!");
	}
	T curr = this->currentEl;
	this->currentEl= this->data[this->currElInd++];

	return curr;
	// TODO: insert return statement here
}

template<typename T>
inline T* ArrayDataSource<T>::sequence(int num)
{
	T* part = new T[num];
	int minimum = this->min(this->capacity, num);
	for (size_t i = 0; i < minimum; i++)
	{
		try {
			part[i]=this->data[this->currElInd];
			this->currElInd++;
		}
		catch (std::out_of_range&) {
			delete[] part;
			break;
		}
	}
	return part;
}

template<typename T>
inline bool ArrayDataSource<T>::hasNext() const
{
	return this->currElInd< this->capacity;
}

template<typename T>
inline T& ArrayDataSource<T>::next()
{
	this->currElInd += 2;
	if (this->currElInd >= this->capacity) {
		this->currElInd -= 2;
		throw("No more elements!");
	}
	this->currentEl = this->data[this->currElInd];
	return this->currentEl;
	// TODO: insert return statement here
}

template<typename T>
inline bool ArrayDataSource<T>::reset()
{
	//we can always return to the beggining of the array
	return true;
}

template <typename T>
inline T ArrayDataSource<T>::operator()()
{
	return this->current();
}

template<typename T>
inline T ArrayDataSource<T>::operator>>(const T right)
{
	return this->current();
}

template<typename T>
inline const ArrayDataSource<T>& ArrayDataSource<T>::operator+(const T& el) const
{
	ArrayDataSource<T>* result = new ArrayDataSource<T>(*this);
	*result += el;
	this->capacity++;
	return *this;
	// TODO: insert return statement here
}

template<typename T>
inline ArrayDataSource<T>& ArrayDataSource<T>::operator+=(T el)
{
	this->data[this->capacity] = el;
	this->capacity++;
	return *this;
	// TODO: insert return statement here
}

template<typename T>
inline ArrayDataSource<T>& ArrayDataSource<T>::operator--()
{
	this->currElInd--;
	if (this->currentEl < 0) this->currentEl = 0;
	this->currentEl = this->data[this->currElInd];
	return *this;
	// TODO: insert return statement here
}

template<typename T>
inline ArrayDataSource<T>& ArrayDataSource<T>::operator--(int num)
{
	this->currElInd -= num;
	if (this->currentEl < 0) this->currentEl = 0;
	this->currentEl = this->data[this->currElInd];
	return *this;
	// TODO: insert return statement here
}

template<typename T>
inline ArrayDataSource<T>::~ArrayDataSource()
{
}

