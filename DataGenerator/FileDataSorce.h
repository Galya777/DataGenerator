#pragma once
#include "DataSource.h"
#include <fstream>
#include <cstdlib>
template <typename T>
class FileDataSorce :public DataSource<T>
{
public:
	FileDataSorce(const char* file);
	
	FileDataSorce(const FileDataSorce& other);
	FileDataSorce<T>& operator=(const FileDataSorce& other);
	FileDataSorce(FileDataSorce&& other);
	FileDataSorce<T>& operator=(FileDataSorce&& other);

	virtual T& current() override;
	virtual T* sequence(int) override;
	virtual bool hasNext() const override;

	virtual T& next() override;
	virtual bool reset() override;
	virtual T operator()() override;
	virtual T operator>>(const T right) override;

	~FileDataSorce<T>() override;

private:
	char* fileName;

	void copy(const FileDataSorce& other);
	void clear();

	int getFileLines();
	T convertData(const char* data);
	bool isDigit(const char* data);
	bool isDouble(const char* data);
};

template<typename T>
inline void FileDataSorce<T>::copy(const FileDataSorce<T>& other)
{
	this->fileName = new char[std::strlen(other.fileName) + 1];
	this->fileName = std::strcpy(this->fileName, other.fileName);
	this->capacity = other.capacity;
	for (size_t i = 0; i < this->capacity; i++)
	{
		this->data[i] = other.data[i];
	}
	this->currElInd = other.currElInd;
	this->currentEl = other.currentEl;
}

template<typename T>
inline void FileDataSorce<T>::clear()
{
	delete[] this->fileName;
}

template<typename T>
inline int FileDataSorce<T>::getFileLines()
{
	std::ifstream file(this->fileName);
	if (!file.is_open()) {
		throw std::runtime_error("File cannot be opened!");
	}
	const int BUFFER = 1000;
	char line[BUFFER];
	int lines = 0;

	while (file.getline(line, BUFFER)) {
		lines++;
	}
	file.close();
}

template<typename T>
inline T FileDataSorce<T>::convertData(const char* data)
{
	if (data == nullptr) return T();

	if (isDigit(data)) return std::atoi(data);
	else if (isDouble(data)) return std::atof(data);
	else if (std::strcmp(data, "true") == 0 || std::strcmp(data, "1") == 0 || std::strcmp(data, "false") == 0 || std::strcmp(data, "0") == 0) 
		return std::strcmp(data, "true") == 0 || std::strcmp(data, "1") == 0;
	else return *data;
}
template<typename T>
inline bool FileDataSorce<T>::isDigit(const char* data)
{
	if (data==nullptr) return false;

	for (int i = 0; i < strlen(data) - 1;++i) {
		if (!std::isdigit(data[i])) return false;
	}
	return true;
}
template<typename T>
inline bool FileDataSorce<T>::isDouble(const char* data)
{
	if (data == nullptr) return false;

	char* end = nullptr;
	std::strtod(data, &end);

	return end != data && *end == '\0';
}
template<typename T>
inline FileDataSorce<T>::~FileDataSorce()
{
	this->clear();
}

template<typename T>
inline FileDataSorce<T>::FileDataSorce(const char* file):DataSource<T>()
{
	this->fileName = new char[std::strlen(file) + 1];
	this->fileName = std::strcpy(this->fileName, file);
	this->currElInd = 0;
	this->currentEl = T();
}

template<typename T>
inline FileDataSorce<T>::FileDataSorce(const FileDataSorce& other)
{
	this->copy(other);
}

template<typename T>
inline FileDataSorce<T>& FileDataSorce<T>::operator=(const FileDataSorce& other)
{
	if (this != &other) {
		this->clear();
		this->copy(other);
	}

	return *this;
}



template<typename T>
inline FileDataSorce<T>::FileDataSorce(FileDataSorce&& other)
{
	this->copy(other);
	other.fileName = nullptr;
}

template<typename T>
inline FileDataSorce<T>& FileDataSorce<T>::operator=(FileDataSorce&& other)
{
	if (this != &other) {
		this->clear();
		this->copy(other);

		other.fileName = nullptr;
	}

	return *this;
}

template<typename T>
inline T& FileDataSorce<T>::current()
{
	if (!this->hasNext()) {
		throw std::out_of_range("No more elements!");
	}
	std::ifstream file(this->fileName);
	if (!file.is_open()) {
		throw std::runtime_error("File cannot be opened!");
	}
	const int BUFFER = 1000;
	char line[BUFFER];
	int lines = this->currElInd;
	int currLine = 0;

	while (file.getline(line, BUFFER)) {
		if (currLine == lines) {
			this->currentEl = convertData(line);
			this->currElInd++;
			return this->currentEl;
		}
		currLine++;
	}
	file.close();
	throw std::out_of_range("No more elements!");
}

template<typename T>
inline T* FileDataSorce<T>::sequence(int count)
{
	this->data = new T[count + 1];
	for (size_t i = 0; i < count; i++)
	{
		this->data[i] = this->current();
	}
	return this->data;
}

template<typename T>
inline bool FileDataSorce<T>::hasNext() const
{
	
	 return this->currElInd<this->capacity;
}

template<typename T>
inline T& FileDataSorce<T>::next()
{
	if (!hasNext()) throw ("No more elements!");
	return this->current();
	// TODO: insert return statement here
}

template<typename T>
inline bool FileDataSorce<T>::reset()
{
	//we can always return to the beggining of the file
	return true;
}

template <typename T>
inline T FileDataSorce<T>::operator()()
{
	return this->current();
}

template<typename T>
inline T FileDataSorce<T>::operator>>(const T right)
{
	return this->current();
}