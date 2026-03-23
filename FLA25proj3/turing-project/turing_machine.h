#ifndef TURING_MACHINE_H
#define TURING_MACHINE_H

#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Tape 
{
    map<long long, char> cells;

    long long head = 0;
    char blank = '_';

    char Read() const;
    char ReadAt(long long pos) const;
    void Write(char value);
};

struct Transition
{
    string oldSymbols;
    string newSymbols;
    string directions;
    string newState;
};

class TuringMachine
{
  public:
    bool LoadFromFile(const string &path);
    bool ValidateInput(const string &input, char &illegalChar, size_t &pos) const;
    string Run(const string &input, bool verbose);

  private:
  
    unordered_set<string> states_;
    unordered_set<char> inputSymbols_;
    unordered_set<char> tapeSymbols_;

    string startState_;
    char blankSymbol_ = '_';

    unordered_set<string> finalStates_;
    int tapeCount_ = 0;
    unordered_map<string, vector<Transition>> transitions_;

    void PrintInstantConfiguration(long long step, const string &state, const vector<Tape> &tapes) const;

    const Transition *FindTransition(const string &state,const string &symbols) const;
    static string ExtractBraceBody(const string &line);
};

#endif // TURING_MACHINE_H
