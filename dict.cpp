#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class WordDict
{
private:
  string *words;
  int *counts;
  int size;
  int capacity;

public:
  WordDict()
  {
    capacity = 10;
    size = 0;
    words = new string[capacity];
    counts = new int[capacity];
    for (int i = 0; i < capacity; i++)
      counts[i] = 0;
  }

  ~WordDict()
  {
    delete[] words;
    delete[] counts;
  }

  void expand()
  {
    int newCap = capacity * 2;
    string *newWords = new string[newCap];
    int *newCounts = new int[newCap];

    for (int i = 0; i < size; i++)
    {
      newWords[i] = words[i];
      newCounts[i] = counts[i];
    }

    delete[] words;
    delete[] counts;
    words = newWords;
    counts = newCounts;
    capacity = newCap;
  }

  void addWord(const string &w)
  {
    for (int i = 0; i < size; i++)
    {
      if (words[i] == w)
      {
        counts[i]++;
        return;
      }
    }
    if (size == capacity)
      expand();
    words[size] = w;
    counts[size] = 1;
    size++;
  }

  void printMoreThan2()
  {
    cout << "Words appearing more than 2 times:\n";
    for (int i = 0; i < size; i++)
    {
      if (counts[i] > 2)
      {
        cout << words[i] << " : " << counts[i] << "\n";
      }
    }
  }

  string mostFrequent()
  {
    int maxC = 0;
    string maxW = "";
    for (int i = 0; i < size; i++)
    {
      if (counts[i] > maxC)
      {
        maxC = counts[i];
        maxW = words[i];
      }
    }
    return maxW;
  }

  int getFreq(const string &w)
  {
    for (int i = 0; i < size; i++)
    {
      if (words[i] == w)
        return counts[i];
    }
    return 0;
  }

  int getSize()
  {
    return size;
  }
};

class TextProcessor
{
private:
  WordDict dict;

public:
  bool readFile(const string &name)
  {
    ifstream fin(name);
    if (!fin.is_open())
      return false;

    string w;
    while (fin >> w)
      dict.addWord(w);

    fin.close();
    return true;
  }

  void process()
  {
    if (dict.getSize() == 0)
    {
      cout << "No words found\n";
      return;
    }

    dict.printMoreThan2();

    string mw = dict.mostFrequent();
    cout << "\nMost frequent word: " << mw
         << " (" << dict.getFreq(mw) << ")\n";
  }

  void writeResult(const string &file)
  {
    ofstream out(file);
    if (!out.is_open())
      return;

    string mw = dict.mostFrequent();
    out << "Most frequent word: " << mw
        << " (" << dict.getFreq(mw) << ")";

    out.close();
  }
};

int main()
{
  TextProcessor tp;

  if (!tp.readFile("input.txt"))
  {
    cout << "Cannot open file\n";
    return 1;
  }

  tp.process();
  tp.writeResult("output.txt");

  return 0;
}
