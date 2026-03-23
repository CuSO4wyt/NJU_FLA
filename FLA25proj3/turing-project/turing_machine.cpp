#include "turing_machine.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace {

string Trim(const string &s)
{
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start])))
    {
        ++start;
    }

    size_t end = s.size();

    while (end > start && isspace(static_cast<unsigned char>(s[end - 1])))
    {
        --end;
    }
    return s.substr(start, end - start);
}

vector<string> SplitCommaSeparated(const string &body)
{
    vector<string> result;
    string token;
    stringstream ss(body);

    while (getline(ss, token, ','))
    {
        token = Trim(token);

        if (!token.empty()) result.push_back(token);
    
    }
    return result;
}

pair<long long, long long> ComputeTapeRange(const Tape &tape, bool includeHeadWhenEmpty)
{
    if (tape.cells.empty())
    {
        if (!includeHeadWhenEmpty) return {0, -1};
        return {tape.head, tape.head};
    }

    long long minPos = tape.cells.begin()->first;
    long long maxPos = tape.cells.rbegin()->first;

    if (includeHeadWhenEmpty)
    {
        minPos = min(minPos, tape.head);
        maxPos = max(maxPos, tape.head);
    }

    return {minPos, maxPos};
}

string ReadTapeRange(const Tape &tape, long long minPos, long long maxPos)
{
    string content;
    for (long long pos = minPos; pos <= maxPos; ++pos)
    {
        content.push_back(tape.ReadAt(pos));
    }
    return content;
}

} // namespace

//读取当前读写头位置的符号
char Tape::Read() const
{
    auto it = cells.find(head);
    return it == cells.end() ? blank : it->second;
}

//在指定位置读取符号
char Tape::ReadAt(long long pos) const
{
    auto it = cells.find(pos);
    return it == cells.end() ? blank : it->second;
}

//在当前读写头位置写入value
void Tape::Write(char value)
{
    if (value == blank) cells.erase(head);
    else cells[head] = value;
}

string TuringMachine::ExtractBraceBody(const string &line)
{
    auto left = line.find('{');
    auto right = line.find('}');

    if (left == string::npos || right == string::npos || right < left) return "";

    auto result = line.substr(left + 1, right - left - 1);
    
    return result;
}

bool TuringMachine::LoadFromFile(const string &path)
{
    ifstream fin(path);

    if (fin.is_open() == false) return false;

    string raw;

    while (getline(fin, raw))
    {
        auto commentPos = raw.find(';');

        if (commentPos != string::npos) raw = raw.substr(0, commentPos);
        

        string line = Trim(raw);

        if (line.empty()) continue; //跳过空行
    

        if (line.rfind("#Q", 0) == 0) //以#Q开头
        {
            for (const auto &s : SplitCommaSeparated(ExtractBraceBody(line)))
            {
                states_.insert(s);
            }
        }
        else if (line.rfind("#S", 0) == 0) //以#S开头
        {
                //插入输入符号
            for (const auto &s: SplitCommaSeparated(ExtractBraceBody(line)))
            {
                if (s.size() == 1) inputSymbols_.insert(s[0]);
                
            }
        } 
        else if (line.rfind("#G", 0) == 0)
        {
            for (const auto &s : SplitCommaSeparated(ExtractBraceBody(line)))
            {
                if (s.size() == 1) tapeSymbols_.insert(s[0]);
                
            }
        }
        else if (line.rfind("#q0", 0) == 0) //以#q0开头
        {
            auto pos = line.find('='); //找到等号位置
            startState_ = Trim(line.substr(pos + 1));
        }
        else if (line.rfind("#B", 0) == 0)
        {
            blankSymbol_ = '_';
        }
        else if (line.rfind("#F", 0) == 0)
        {
            for (const auto &s : SplitCommaSeparated(ExtractBraceBody(line)))
            {
                finalStates_.insert(s);
            }
        }
        else if (line.rfind("#N", 0) == 0)
        {
            auto pos = line.find('=');
            tapeCount_ = stoi(Trim(line.substr(pos + 1)));
        }
        else
        {
            string oldState, oldSymbols, newSymbols, directions, newState;
            stringstream ss(line);

            ss >> oldState >> oldSymbols >> newSymbols >> directions >>
                newState;

            if (oldState.empty() || newState.empty()) continue;

            transitions_[oldState].push_back(Transition{oldSymbols, newSymbols, directions, newState});
        }
    }
    return true;
}


//验证输入字符串是否合法
bool TuringMachine::ValidateInput(const string &input, char &illegalChar, size_t &pos) const
{
    for (size_t i = 0; i < input.size(); ++i)
    {
        if (inputSymbols_.count(input[i]) == false)
        {
            illegalChar = input[i];
            pos = i;
            return false;
        }
    }
    return true;
}

const Transition *TuringMachine::FindTransition(const string &state, const string &symbols) const
{
    auto it = transitions_.find(state);

    if (it == transitions_.end())return nullptr;
    
    for (const auto &t : it->second)
    {
        if (t.oldSymbols.size() != static_cast<size_t>(tapeCount_) || t.newSymbols.size() != static_cast<size_t>(tapeCount_) || t.directions.size() != static_cast<size_t>(tapeCount_))  continue;
        
        bool matched = true;
        for (int i = 0; i < tapeCount_; ++i)
        {
            char expect = t.oldSymbols[i];
            char current = symbols[i];

            if (expect == '*')
            {
                if (current == blankSymbol_)
                {
                    matched = false;
                    break;
                }
            } 
            else if (expect != current)
            {
                matched = false;
                break;
            }
        }

        if (matched) return &t;

    }
    return nullptr;
}

void TuringMachine::PrintInstantConfiguration( long long step, const string &state, const vector<Tape> &tapes) const
{
    cout << "Step   : " << step << '\n';
    cout << "State  : " << state << '\n';

    for (int i = 0; i < tapeCount_; ++i)
    {
        const auto &tape = tapes[i];

        auto [minPos, maxPos] = ComputeTapeRange(tape, true);

        vector<long long> positions;

        for (long long p = minPos; p <= maxPos; ++p)
        {
            positions.push_back(p);
        }

        string indexLine = "Index" + to_string(i) + " : ";
        string tapeLine = "Tape" + to_string(i) + "  : ";
        string headLine = "Head" + to_string(i) + "  : ";

        for (size_t idx = 0; idx < positions.size(); ++idx)
        {
            long long pos = positions[idx];
            string indexStr = to_string(llabs(pos));
            size_t width = indexStr.size();

            bool last = (idx + 1 == positions.size());

            indexLine += indexStr;

            if (!last) indexLine.push_back(' ');
            

            string tapeStr(1, tape.ReadAt(pos));

            if (width > tapeStr.size()) tapeLine += tapeStr + string(width - tapeStr.size(), ' ');
            else tapeLine += tapeStr;

            if (!last) tapeLine.push_back(' ');
    

            if (pos == tape.head)
            {
                headLine += "^";
                if (width > 1)
                {
                    headLine += string(width - 1, ' ');
                }
            }
            else {
                headLine += string(width, ' ');
            }

            if (!last) headLine.push_back(' ');

        }

        cout << indexLine << '\n';
        cout << tapeLine << '\n';
        cout << headLine << '\n';
    }
    cout << string(45, '-') << '\n';
}

string TuringMachine::Run(const string &input, bool verbose)
{
    vector<Tape> tapes(tapeCount_);

    for (auto &t : tapes)
    {
        t.blank = blankSymbol_;
    }

    for (size_t i = 0; i < input.size(); ++i)
    {
        tapes[0].cells[static_cast<long long>(i)] = input[i];
    }

    string currentState = startState_;
    long long step = 0;

    if (verbose) PrintInstantConfiguration(step, currentState, tapes);
    

    while (true)
    {
        string currentSymbols;
        currentSymbols.reserve(tapeCount_);

        for (const auto &t :tapes)
        {
            currentSymbols.push_back(t.Read());
        }

        const Transition *trans = FindTransition(currentState, currentSymbols);

        if (trans == nullptr) break;


        for (int i = 0; i < tapeCount_; ++i)
        {
            char writeSymbol = trans->newSymbols[i];

            char symbolToWrite = writeSymbol == '*' ? currentSymbols[i] : writeSymbol;
            tapes[i].Write(symbolToWrite);
        }

        for (int i = 0; i < tapeCount_; ++i)
        {
            char dir = trans->directions[i];

            if (dir == 'l')
            {
                tapes[i].head -= 1;
            } 
            else if (dir == 'r') 
            {
                tapes[i].head += 1;
            }
        }

        currentState = trans->newState;
        step += 1;

        if (verbose) PrintInstantConfiguration(step, currentState, tapes);
        
    }

    string result;
    auto [minPos, maxPos] = ComputeTapeRange(tapes[0], false);
    if (minPos <= maxPos) result = ReadTapeRange(tapes[0], minPos, maxPos);

    return result;
}
