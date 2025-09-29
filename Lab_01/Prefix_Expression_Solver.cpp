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
    bool Status_Setter = true, Token_Status = true;
    cout << "Enter a prefix equation to start: ";
    getline(cin,Equation);

    Tokenizer(Equation);

    if(Individual_Tokens.size() < 26)
    {
        while(true)
        {
            if(Individual_Tokens.size() == 1)
            {
                break;
            }

            for(int i = 0; i < Individual_Tokens.size(); i++)
            {
                if(Token_Status)
                {
                    cout << "Token: " << Individual_Tokens[i] << endl;
                }

                if(Individual_Tokens[i] == "+" || Individual_Tokens[i] == "-" ||Individual_Tokens[i] == "*" ||Individual_Tokens[i] == "/")
                {            
                    if(Individual_Tokens[i + 1] == "[]" ||Individual_Tokens[i + 1] == "{}" || Individual_Tokens[i + 1] == "()")
                    {
                        cout << "Token: " << Individual_Tokens[i + 1] << endl;
                        Individual_Tokens.erase(Individual_Tokens.begin() + (i + 1));
                    }

                    if(Individual_Tokens[i + 1] != "+" && Individual_Tokens[i + 1] != "-" && Individual_Tokens[i + 1] != "*" && Individual_Tokens[i + 1] != "/" )
                    {
                        if(Individual_Tokens[i + 2] != "+" && Individual_Tokens[i + 2] != "-" && Individual_Tokens[i + 2] != "*" && Individual_Tokens[i + 2] != "/" )
                        {
                            int Left, Right, Result_I;
                            char Operand;
                            string Result_S;

                            istringstream iss_01(Individual_Tokens[i + 1]);
                            iss_01 >> Left;

                            istringstream iss_02(Individual_Tokens[i + 2]);
                            iss_02 >> Right;

                            istringstream iss_03(Individual_Tokens[i]);
                            iss_03 >> Operand;

                            Result_I = Operand_Functions(Left, Operand, Right);
                            ostringstream oss;
                            oss << Result_I;
                            Result_S = oss.str();
                            
                            if(Token_Status)
                            {
                                cout << "Token: " << Individual_Tokens[i + 1] << endl << "Token: " << Individual_Tokens[i + 2] << endl;
                            }

                            cout << "Applied Operator: " << Operand << endl << "Left: " << Left << " Right: " << Right << " Result: " << Result_S << endl;
                            
                            for(int j = 0; j < 2; j++)
                            {
                                Individual_Tokens.erase(Individual_Tokens.begin() + i);
                            }
                            
                            Individual_Tokens[i] = Result_S;
                            Equation = Result_S;
                        }
                    }
                }

                if(i == Individual_Tokens.size() - 1 && Status_Setter)
                {
                    Status_Setter = false;
                    Token_Status = false;
                }
            }
        }
    }
    else
    {
        cout << "Equation size exceeding solution limit.";
    }

    cout << "Result: " << Equation;
}