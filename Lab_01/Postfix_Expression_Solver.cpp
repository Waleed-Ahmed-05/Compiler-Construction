#include <iostream>
#include <vector>
#include <sstream>
#include <string>

using namespace std;

vector<string> Individual_Tokens;

void Tokenizer(string Equation)
{
    string Tokens;
    istringstream iss(Equation);

    while (iss >> Tokens) 
    {
        Individual_Tokens.push_back(Tokens);
    }
}

int Operand_Functions(int Left, char Operand, int Right)
{
    int Result = 0;
    
    if(Operand == '+') 
    {
        Result = Left + Right;
    }
    else if(Operand == '-') 
    {
        Result = Left - Right;
    }
    else if(Operand == '/') 
    {
        if(Right != 0)
        {
            Result = Left / Right;
        }
        else
        {
            cout << "Error: Division by zero!" << endl;
        }
    }
    else if(Operand == '*') 
    {
        Result = Left * Right;
    }
    
    return Result;
}

int main()
{
    string Equation;
    cout << "Enter a postfix equation to start: ";
    getline(cin,Equation);

    Tokenizer(Equation);

    for(int i = 0; i < Individual_Tokens.size(); i++)
    {
        cout << "Token: " << Individual_Tokens[i] << endl;

        if(Individual_Tokens[i] == "+" || Individual_Tokens[i] == "-" || Individual_Tokens[i] == "/" || Individual_Tokens[i] == "*")
        {
            int Left = 0, Right = 0, Result_I = 0;
            char Operand;
            string Result_S;

            istringstream iss_01(Individual_Tokens[i - 2]);
            iss_01 >> Left;

            istringstream iss_02(Individual_Tokens[i - 1]);
            iss_02 >> Right;
            
            istringstream iss_03(Individual_Tokens[i]);
            iss_03 >> Operand;
            
            Result_I = Operand_Functions(Left, Operand, Right);
            ostringstream oss;
            oss << Result_I;
            Result_S = oss.str();
            
            cout << "Applied Operator: " << Individual_Tokens[i] << endl << "Left: " << Left << " Right: " << Right << " Result: " << Result_S << endl;

            for(int j = 0; j < 2; j++)
            {
                Individual_Tokens.erase(Individual_Tokens.begin() + (i - 2));
            }

            Individual_Tokens[i - 2] = Result_S;
            i = i - 2;
            Equation = Result_S;
        }
        else
        {
            if(Individual_Tokens[i] == "[]" || Individual_Tokens[i] == "{}" || Individual_Tokens[i] == "()")
            {
                Individual_Tokens.erase(Individual_Tokens.begin() + i);

                i = i - 1;
            }
            else if(Individual_Tokens[i] == "]" || Individual_Tokens[i] == "}" || Individual_Tokens[i] == ")")
            {
                Individual_Tokens.erase(Individual_Tokens.begin() + (i - 2));
                Individual_Tokens.erase(Individual_Tokens.begin() + (i - 1));

                i = i - 2;
            }
        }
    }

    cout << "Result: " << Equation;
}