#include <iostream>
#include <cstring>
#include <fstream>
#include "DefaultDataSource.h"
#include "FileDataSorce.h"
#include "AlternateDataSource.h"
#include "ArrayDataSource.h"
#include "GeneratorDataSource.h"
#pragma warning(disable:4996)
const int WORDS_NEEDED = 25;
const int SOURCES = 3;
const int INTO_FILE = 1000;
const int MAX_FILE = 100;
//return the n-th fibonachi number
int fib(int n) {
    if (n == 0) return 0;
    if (n == 1 || n == 2) return 1;
    return fib(n - 1) + fib(n - 2);
}
//store certain number of fibonachi nums into an array
int* fibNims(int cnt) {
    int* fibs = new int[cnt + 1];
    for (size_t i = 0; i < cnt; i++)
    {
        fibs[i] = fib(i);
    }
    return fibs;
}
//returns the n-th prime number
int prime(int n) {
    return n % 2 == 0 ? n + 1 : n + 2;
}
int* primeNums(int cnt) {
    int* primes = new int[cnt + 1];
    for (size_t i = 0; i < cnt; i++)
    {
        primes[i] = prime(i);
    }
    return primes;
}
char* wordGenerator() {
    char* word = new char[10];
    for (size_t i = 0; i < 10; i++)
    {
        word[i] = ('a' + std::rand() % 26);
    }
    word[10] = '\0';
    return word;
}char** words(int cnt) {
    char** words = new char* [cnt];
    for (size_t i = 0; i < cnt; i++)
    {
        words[i] = new char[10];
        strcpy(words[i], wordGenerator());
    }
    return words;
}
int* randNums(int cnt) {
    int* rands = new int[cnt];
    for (size_t i = 0; i < cnt; i++)
    {
        rands[i] = std::rand() + i;
    }
    return rands;
}
int main()
{
    srand(time(0));
    //task1
    DataSource<char*>* wordsGenerator = new GeneratorDataSource<char*>(words, WORDS_NEEDED);
    std::cout << "25 sentances: " << "\n";
    char** sentances = new char* [WORDS_NEEDED+1];
    if (!sentances) {
        std::cout << "Bad memory allocation!\n";
        return -1;
    }
    sentances = wordsGenerator->sequence(WORDS_NEEDED);
    for (size_t i = 0; i < WORDS_NEEDED; i++)
    {
        std::cout << sentances[i] << "\n";
    }
    std::cout << "\n";


    //task2
    DataSource<int>* fibGenerator = new GeneratorDataSource<int>(fibNims, WORDS_NEEDED);
    DataSource<int>* primeGenerator = new GeneratorDataSource<int>(primeNums, WORDS_NEEDED);
    DataSource<int>* randomGenerator = new GeneratorDataSource<int>(randNums, WORDS_NEEDED);
    int* fibonaccies = new int[WORDS_NEEDED + 1];
    if (!fibonaccies) {
        std::cout << "Bad memory allocation!\n";
        return -1;
    }
    try {
       fibonaccies = fibGenerator->sequence(WORDS_NEEDED);
    }
    catch (std::exception& error) {
        std::cerr << "Exception!";
        return 1;
    }
    
    DataSource<int>* sources[SOURCES] = { primeGenerator, randomGenerator, new ArrayDataSource<int>(fibonaccies, WORDS_NEEDED) };

    DataSource<int>* alternateGenerator = new AlternateDataSource<int>(sources, SOURCES);
   
    std::cout << "Enter file name: \n";
    char fileName[MAX_FILE];
    std::cin.getline(fileName, MAX_FILE);
    std::ofstream out(fileName, std::ios::binary);
    if (!out) {
        std::cout << "Problem with opening file!\n";
        return 1;
    }
    int* dataForFile = new int[INTO_FILE];
    try {
        dataForFile = alternateGenerator->sequence(INTO_FILE);
    }
    catch (std::exception& error) {
        std::cerr << "Exception!";
        return 1;
    }
    out.write(reinterpret_cast<const char*>(&dataForFile), sizeof(dataForFile));
    out.close();

    std::ifstream in(fileName, std::ios::binary);
    if (!in) {
        std::cout << "Problem with opening file!\n";
        return 1;
    }
    int* dataFromFile = new int[INTO_FILE];
    in.read(reinterpret_cast<char*>(&dataFromFile), sizeof(dataFromFile));
    in.close();

    std::ofstream outTxt("generated.txt");
    if (!outTxt) {
        std::cout << "Problem with opening file!\n";
        return 1;
    }
    int* dataForTextFile = new int[INTO_FILE];
    try {
        dataForTextFile = alternateGenerator->sequence(INTO_FILE);
    }
    catch (std::exception& error) {
        std::cerr << "Exception!";
        return 1;
    }
    for (size_t i = 0; i < INTO_FILE; i++)
    {
        outTxt << dataForTextFile[i] << "\n";
    }

    DataSource<int>* fileGenerator = new FileDataSorce<int>("generated.txt""generated.txt");
    int* textData = new int[INTO_FILE];
    try {
        textData = fileGenerator->sequence(INTO_FILE);
    }
    catch (std::exception& error) {
        std::cerr << "Exception!";
        return 1;
    }
    std::cout << "Read from file: \n";
    for (size_t i = 0; i < INTO_FILE; i++)
    {
        std::cout << textData[i] << "\n";
    }


    outTxt.close();


    //delete the memory used
    delete fileGenerator;
    delete alternateGenerator;
    delete sources;
    delete fibGenerator;
    delete primeGenerator;
    delete randomGenerator;
    delete[] dataForFile;
    delete[] sentances;
    delete[] fibonaccies;
    delete[] dataFromFile;
    delete[] textData;
    delete[] dataForTextFile;

    return 0;
}

