#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> split(const string &text, char delimiter)
{
  vector<string> words;
  string current;

  for (char c : text)
  {
    if (c == delimiter)
    {
      if (!current.empty())
      { // avoid pushing empty "words"
        words.push_back(current);
        current.clear();
      }
    }
    else
    {
      current += c;
    }
  }

  if (!current.empty())
  { // catch the last word (no trailing delimiter)
    words.push_back(current);
  }
  return words;
}

int main()
{
  string sentence;
  cout << "Enter a sentence: ";
  getline(cin, sentence);

  vector<string> words = split(sentence, ' ');

  cout << "Found " << words.size() << " words:\n";
  for (const string &w : words)
  {
    cout << "[" << w << "]" << endl;
  }

  return 0;
}
