#include <iostream>

#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <stack>

using namespace std;


struct TransitionKey
{
    string state;
    char input;
    char stackTop;
};

struct TransitionVal
{
    string nextState;
    string replaceSeq; 
};

struct KeyHash
{
    size_t operator()(const TransitionKey &k) const noexcept
    {
        size_t h1 = hash<string>{}(k.state);
        size_t h2 = hash<int>{}(static_cast<int>(k.input));
        size_t h3 = hash<int>{}(static_cast<int>(k.stackTop));

        size_t tmp = h1 ^ (h2 << 1);
        tmp = tmp << 1;
        tmp = tmp ^ h3;

        return tmp;

    }
};

struct KeyEq
{   
    bool operator()(const TransitionKey &a, const TransitionKey &b) const noexcept
    {
        if(a.state == b.state && a.input == b.input && a.stackTop == b.stackTop)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

};


struct PDA
{
    unordered_set<string> states;

    unordered_set<char> inputAlphabet;
    unordered_set<char> stackAlphabet;
    string startState;

    char startStackSym{};

    unordered_set<string> finalStates;
    unordered_map<TransitionKey, TransitionVal, KeyHash, KeyEq> transitions;
};


static string trim(const string &s) //去除字符串前后的空白字符
{
    size_t l = 0;

    while (l < s.size() && isspace(static_cast<unsigned char>(s[l]))) 
    {
        l = l + 1;
    }

    size_t r = s.size();

    while (r > l && isspace(static_cast<unsigned char>(s[r - 1])))
    {
        r = r - 1;
    } 

    return s.substr(l, r - l);
}


static void splitCommaContent(const string &content, vector<string> &out) //按逗号分割字符串内容
{
    string token;

    for (char ch : content)
    {
        if (ch == ',')
        {
            if (token.empty() == false) 
            {
                out.push_back(token);   //避免添加空token
            }

            token.clear();
        } 
        else
        {
            //忽略空白字符
            if (isspace(static_cast<unsigned char>(ch)) == false) 
            {
                token.push_back(ch);

            }
        }
    }

    if (token.empty() == false)  
    {
        out.push_back(token);

    }
}



static bool parseSetLine(const string &line, const string &prefix, vector<string> &items) 
{
    if (line.rfind(prefix, 0) != 0)  return false; //检查前缀

    auto posL = line.find('{');
    auto posR = line.find('}');

    if (posL == string::npos || posR == string::npos || posR <= posL) return false; //检查大括号位置

    string inside = line.substr(posL + 1, posR - posL - 1);
    splitCommaContent(inside, items);

    return true;
}

static bool parseSingleLine(const string &line, const string &prefix, string &value)
{
    if (line.rfind(prefix, 0) != 0) return false; //检查前缀

    auto pos = line.find('=');

    if (pos == string::npos) return false; //检查等号位置

    string right = trim(line.substr(pos + 1));
    value = right;
    return true;
}

static bool loadPDA(const string &path, PDA &pda)
{
    ifstream fin(path);

    string raw;
    vector<string> lines;

    while (getline(fin, raw))
    {
        string line = trim(raw);

        if (line.empty()) continue;
        if (line[0] == ';') continue;

        auto sem = line.find(';');

        if (sem != string::npos) //处理注释
        {
            line = trim(line.substr(0, sem));
            if (line.empty()) continue;
        }

        lines.push_back(line);
    }

    for (const auto &line : lines)
    {
        vector<string> tmp;

        if (parseSetLine(line, "#Q", tmp))
        {
            for (auto &s : tmp) 
            {
                pda.states.insert(s); //添加状态
            }
            continue;
        }

        tmp.clear();

        //解析输入字母表
        if (parseSetLine(line, "#S", tmp)) 
        {
            for (auto &s : tmp)
            {
                if (!s.empty()) pda.inputAlphabet.insert(s[0]);
            }
            continue;
        }
        tmp.clear();

        //解析栈字母表
        if (parseSetLine(line, "#G", tmp))
        {
            for (auto &s : tmp)
            {
                if (!s.empty())  pda.stackAlphabet.insert(s[0]);
            }
            continue;
        }
        string val;
        if (parseSingleLine(line, "#q0", val)) //解析起始状态
        {
            pda.startState = trim(val);
            continue;
        }
        if (parseSingleLine(line, "#z0", val)) //解析起始栈符号
        {
            val = trim(val);
            if (!val.empty()) pda.startStackSym = val[0];
            continue;
        }

        tmp.clear();
        if (parseSetLine(line, "#F", tmp)) //解析终止状态
        {
            for (auto &s : tmp) pda.finalStates.insert(s);
            continue;
        }
    }

    for (const auto &line : lines)
    {
        if (!line.empty() && line[0] == '#') continue; //跳过配置行

        string part;
        vector<string> segs;

        for (char ch : line)
        {
            if (isspace(static_cast<unsigned char>(ch))) //按空白字符分割
            {
                if (part.empty() == false) //避免添加空部分
                {
                    segs.push_back(part);
                    part.clear();
                }
            }
            else
            {
                part.push_back(ch);
            }
        }

        if (part.empty() == false) segs.push_back(part); //添加最后一个部分

        if (segs.size() != 5) continue; //每行必须有5个部分

        TransitionKey key;
        key.state = segs[0];
        key.input = segs[1][0];
        key.stackTop = segs[2][0];

        TransitionVal val;
        val.nextState = segs[3];
        val.replaceSeq = segs[4];

        pda.transitions.emplace(key, val);
    }

    return true;
}

static bool simulatePDA(const PDA &pda, const string &input)
{
    string currentState = pda.startState;
    vector<char> stack;
    stack.push_back(pda.startStackSym);

    size_t pos = 0;

    auto applyTransition = [&](char symbol, string &state, vector<char> &stk) -> bool
    {

        if (stk.empty()) return false; //栈为空无法转换

        char top = stk.back();
        TransitionKey key{state, symbol, top};
        auto it = pda.transitions.find(key);

        if (it == pda.transitions.end()) return false; //未找到有效

        const TransitionVal &tv = it->second;
        stk.pop_back();
        if (tv.replaceSeq != "_")
        {  
            //逆序入栈
            for (auto itc = tv.replaceSeq.rbegin(); itc != tv.replaceSeq.rend(); ++itc)
            {
                stk.push_back(*itc);
            }
        }
        state = tv.nextState;
        return true;
    };

    while (true)
    {
        bool moved = false;

        if (pos < input.size())
        {
            if (applyTransition(input[pos], currentState, stack))
            {
                pos = pos + 1;
                moved = true;
            }
            else if (applyTransition('_', currentState, stack))
            {
                moved = true;
            }
        }
        else
        {
        
            if (applyTransition('_', currentState, stack))
            {
                moved = true;
            }
        }

        if (moved == false)
        break;
    }

    return pos == input.size() && pda.finalStates.count(currentState) > 0;
}

int main(int argc, char *argv[])
{

    //if(argc == 1){
    //    return 1;
    //}


    string pdaPath = argv[1];
    string input = argv[2];

    PDA pda;

    loadPDA(pdaPath, pda); 

    for (char ch : input)
    {
        if (pda.inputAlphabet.find(ch) == pda.inputAlphabet.end()) //检查输入符号是否在输入字母表中
        {
            cout << "illegal input" << endl;

            return 0;
        }
    }

    bool accepted = simulatePDA(pda, input);

    if (accepted == true)
    {
        cout << "true" << endl;
        
    }  
    else
    {
        cout << "false" << endl;
    }


    //cout<<"This is for testing"<<endl;

    return 0;
}