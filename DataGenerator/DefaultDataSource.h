#pragma once
#include "DataSource.h"
template <typename T>
class DefaultDataSource final:public DataSource<T>
{
public:
	DefaultDataSource();
	~DefaultDataSource() override;
	virtual T& current() override; 
	virtual T* sequence(int) override;
	virtual bool hasNext() const override;

	virtual T& next() override;
	virtual bool reset() override;
    virtual T operator()() override;
	virtual T operator>>(const T right) override;
private:

};

template<typename T>
inline DefaultDataSource<T>::DefaultDataSource():DataSource<T>()
{
	
}

template<typename T>
inline DefaultDataSource<T>::~DefaultDataSource()
{
	
}

template<typename T>
inline T& DefaultDataSource<T>::current()
{
	return T();
}

template<typename T>
inline T* DefaultDataSource<T>::sequence(int length)
{
	for (size_t i = 0; i < length; i++)
	{
		this->data[i] = T();
	}
	return this->data;
}

template<typename T>
inline bool DefaultDataSource<T>::hasNext() const
{
	return true;
}

template<typename T>
inline T& DefaultDataSource<T>::next()
{
	// TODO: insert return statement here
	return T();
	
}

template<typename T>
inline bool DefaultDataSource<T>::reset()
{
	return true;
}



template <typename T>
inline T DefaultDataSource<T>::operator()()
{
	return this->current();
}

template<typename T>
inline T DefaultDataSource<T>::operator>>(const T right)
{
	return this->current();
}








