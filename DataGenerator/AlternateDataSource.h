#pragma once
#include "DataSource.h"
template <typename T>
class AlternateDataSource :public DataSource<T>
{
public:

	AlternateDataSource(DataSource<T>** sources, int size);
	AlternateDataSource(const AlternateDataSource& other);
	AlternateDataSource(AlternateDataSource&& other);
	AlternateDataSource& operator=(const AlternateDataSource& other);
	AlternateDataSource& operator=(AlternateDataSource&& other);

	virtual T& current() override;
	virtual T* sequence(int) override;
	virtual bool hasNext() const override;

	virtual T& next() override;
	virtual bool reset() override;
	virtual T operator()() override;
	virtual T operator>>(const T right) override;

	~AlternateDataSource();
private:
	DataSource<T>** sources;
	int sourceSize;

	void copy(const AlternateDataSource& other);
	void clear();

	
};

template<typename T>
inline AlternateDataSource<T>::~AlternateDataSource()
{
	this->clear();
}

template<typename T>
inline void AlternateDataSource<T>::copy(const AlternateDataSource& other)
{
	this->capacity = other.capacity;
	for (size_t i = 0; i < this->capacity; i++)
	{
		this->data[i] = other.data[i];
	}
	this->currentEl = other.currentEl;
	this->currElInd = other.currElInd;
	this->sourceSize = other.sourceSize;
	for (size_t i = 0; i < this->sourceSize; i++)
	{
		this->sources[i] = other.sources[i];
	}
}

template<typename T>
inline void AlternateDataSource<T>::clear()
{
	for (size_t i = 0; i < this->sourceSize; i++)
	{
		delete[] this->sources[i];
	}
	delete[] this->sources;
}


template<typename T>
inline AlternateDataSource<T>::AlternateDataSource(DataSource<T>** sources, int size):DataSource<T>()
{
	this->currentEl = T();
	this->currElInd = 0;
	this->sourceSize = size;
	
		this->sources = sources;
	
}

template<typename T>
inline AlternateDataSource<T>::AlternateDataSource(const AlternateDataSource& other)
{
	this->copy(other);
}

template<typename T>
inline AlternateDataSource<T>& AlternateDataSource<T>::operator=(const AlternateDataSource& other)
{
	if (this != &other) {
		this->clear();
		this->copy(other);
	}

	return *this;
}



template<typename T>
inline AlternateDataSource<T>::AlternateDataSource(AlternateDataSource&& other) 
{
	this->copy(other);
	other.sources = nullptr;
}

template<typename T>
inline AlternateDataSource<T>& AlternateDataSource<T>::operator=(AlternateDataSource&& other) 
{
	if (this != &other) {
		this->clear();
		this->copy(other);

		other.sources = nullptr;
	}

	return *this;
}

template<typename T>
inline T& AlternateDataSource<T>::current()
{
	int ind = this->currElInd % this->sourceSize;
	this->currElInd++;
	return this->sources[ind]->current();

	// TODO: insert return statement here
}

template<typename T>
inline T* AlternateDataSource<T>::sequence(int num)
{
	T* part = new T[num];
	int minimum = this->min(this->capacity, num);
	for (size_t i = 0; i < minimum; i++)
	{
		try {
			part[i] = this->data[this->currElInd];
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
inline bool AlternateDataSource<T>::hasNext() const
{
	for (size_t i = 0; i < this->sourceSize; i++)
	{
		DataSource<T>* curr = this->sources[i];
		if (curr->hasNext()) {
			return true;
		}
	}
	return false;
}

template<typename T>
inline T& AlternateDataSource<T>::next()
{
	for (size_t i = 0; i < this->sourceSize; i++)
	{
		DataSource<T>* curr = this->sources[i];
		if (curr->hasNext()) {
			return curr->next();
		}
	}
	return this->currentEl;
	// TODO: insert return statement here
}

template <typename T>
inline bool AlternateDataSource<T>::reset()
{
	//we can always start from the begging
	return true;
}

template <typename T>
inline T AlternateDataSource<T>::operator()()
{
	return this->current();
}

template<typename T>
inline T AlternateDataSource<T>::operator>>(const T right)
{
	return this->current();
}