#pragma once
#include "DataSource.h"
template <typename T>
class GeneratorDataSource :public DataSource<T>
{
public:
	GeneratorDataSource(T* fncs(int), int size);
	GeneratorDataSource(const GeneratorDataSource& other);
	GeneratorDataSource(GeneratorDataSource&& other);
	GeneratorDataSource& operator=(const GeneratorDataSource& other);
	GeneratorDataSource& operator=(GeneratorDataSource&& other);

	virtual T& current() override;
	virtual T* sequence(int) override;
	virtual bool hasNext() const override;

	virtual T& next() override;
	virtual bool reset() override;
	virtual T operator()() override;
	virtual T operator>>(const T right) override;

	~GeneratorDataSource() override;
private:
	T* (*fncs)(int);
	int fncSize;

	void copy(const GeneratorDataSource& other);
	void clear();
};

template<typename T>
inline GeneratorDataSource<T>::GeneratorDataSource(T* fncs(int), int size): DataSource<T>()
{
	this->fncSize = size;
	
	this->fncs = fncs;
	this->currentEl = T();
	this->currElInd = 0;
}


template<typename T>
inline GeneratorDataSource<T>::GeneratorDataSource(const GeneratorDataSource& other)
{
	this->copy(other);
}

template<typename T>
inline GeneratorDataSource<T>& GeneratorDataSource<T>::operator=(const GeneratorDataSource& other)
{
	if (this != &other) {
		this->clear();
		this->copy(other);
	}

	return *this;
}



template<typename T>
inline GeneratorDataSource<T>::GeneratorDataSource(GeneratorDataSource&& other)
{
	this->copy(other);
	other.fncs = nullptr;
}

template<typename T>
inline GeneratorDataSource<T>& GeneratorDataSource<T>::operator=(GeneratorDataSource&& other)
{
	if (this != &other) {
		this->clear();
		this->copy(other);

		other.fncs = nullptr;
	}

	return *this;
}
template<typename T>
inline T& GeneratorDataSource<T>::current()
{
	this->data = this->sequence(this->currElInd + 1);
	T& thisOne = this->data[this->currElInd - 1];
	return thisOne;
	// TODO: insert return statement here
}
template<typename T>
inline T* GeneratorDataSource<T>::sequence(int cnt)
{
	this->data = this->fncs(cnt);
	this->currElInd = this->capacity;
	return this->data;
}
template<typename T>
inline bool GeneratorDataSource<T>::hasNext() const
{
	//there ia always a next element
	return true;
}
template<typename T>
inline T& GeneratorDataSource<T>::next()
{
	this->data = this->sequence(this->currElInd + 2);
	T& thisOne = this->data[this->currElInd - 2];
	return thisOne;
	// TODO: insert return statement here
}
template<typename T>
inline bool GeneratorDataSource<T>::reset()
{
	this->currElInd = 0;
	this->capacity = sizeof(this->data) - 1;
	T* newData = this->fncs(this->capacity);
	for (size_t i = 0; i < this->capacity; i++)
	{
		if (this->data[i] != newData[i]) return false;
	}
	this->data = new T();
	return true;
}
template <typename T>
inline T GeneratorDataSource<T>::operator()()
{
	return this->current();
}

template<typename T>
inline T GeneratorDataSource<T>::operator>>(const T right)
{
	return this->current();
}

template<typename T>
inline GeneratorDataSource<T>::~GeneratorDataSource()
{
	this->clear();
}

template<typename T>
inline void GeneratorDataSource<T>::copy(const GeneratorDataSource& other)
{
	this->capacity = other.capacity;
	for (size_t i = 0; i < this->capacity; i++)
	{
		this->data[i] = other.data[i];
	}
	this->currentEl = other.currentEl;
	this->currElInd = other.currElInd;
	this->fncSize = other.fncSize;
	for (size_t i = 0; i < this->fncSize; i++)
	{
		this->fncs[i] = other.fncs[i];
	}
}

template<typename T>
inline void GeneratorDataSource<T>::clear()
{
       //delete this->fncs;
}



