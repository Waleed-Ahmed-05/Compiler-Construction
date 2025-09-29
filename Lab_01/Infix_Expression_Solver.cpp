#include <iostream>
#include <vector>
#include <cctype>
using namespace std;

vector<int> LI_RI_R(3, 0);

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

int Extract_Number(string Equation, int &Post_Number, bool Reverse)
{
    string Extracted_Number = "";

    if(Reverse)
    {
        while(Post_Number >= 0 && isdigit(Equation[Post_Number]))
        {
            Extracted_Number = Equation[Post_Number] + Extracted_Number;
            Post_Number--;
        }
    }
    else
    {
        while(Post_Number < Equation.size() && isdigit(Equation[Post_Number]))
        {
            Extracted_Number += Equation[Post_Number];
            Post_Number++;
        }
    }

    return stoi(Extracted_Number);
}

void Simplify_Equation(string Equation,int i)
{
    int Post_Left_Number = i - 3;
    int Left = Extract_Number(Equation, Post_Left_Number, true);
    char Operand = Equation[i - 2];
    int Right = Equation[i - 1] - '0';
    int Result = Operand_Functions(Left, Operand, Right);
    
    cout << "Applied operator: " << Operand << endl << "Left: " << Left << " Right: " << Right << " Result: " << Result;
    
    LI_RI_R[0] = Post_Left_Number;
    LI_RI_R[1] = i - 2;
    LI_RI_R[2] = Result;
}

void Simplify_Simplified_Equation(string Equation,int i, bool State)
{
    int Post_Left_Number = i - 1;
    int Left = Extract_Number(Equation, Post_Left_Number, true);
    char Operand = Equation[i];
    int Post_Right_Number = i + 1;
    int Right = Extract_Number(Equation, Post_Right_Number, false);
    int Result = Operand_Functions(Left, Operand, Right);
    
    cout << endl << "Applied operator: " << Operand << endl << "Left: " << Left << " Right: " << Right << " Result: " << Result;
    
    LI_RI_R[0] = Post_Left_Number + 1;
    LI_RI_R[1] = Post_Right_Number - 1;
    LI_RI_R[2] = Result;
}

int main() 
{
    string Equation, Simplified_Equation, Result;
    cout << "Enter an equation to begin: ";
    cin >> Equation;
    
    if (Equation.length() <= 25)
    {
        bool Parentheses_Solved = false;
        bool Parentheses_Found = false;

        for(int i = 0; i < Equation.length(); i++)
        {
            cout << "Token: " << Equation[i];
            
            if(Equation[i] == '(' || Equation[i] == '[')
            {
                Parentheses_Found = true;
            }
            
            if(Equation[i] == ')' || Equation[i] == ']')
            {
                cout << endl;
                Simplify_Equation(Equation, i);
                Result = to_string(LI_RI_R[2]);
                Parentheses_Solved = true;
                Parentheses_Found = false;
            }
            
            if(Parentheses_Solved)
            {
                Simplified_Equation += Result;
                Parentheses_Solved = false;
            }
            else if(!Parentheses_Found)
            {
                Simplified_Equation += Equation[i];
            }
            
            if(i != Equation.length() - 1)
            {
                cout << endl;
            }
        }
        
        Equation = Simplified_Equation;
        Simplified_Equation = "";
        
        char Operands[4] = {'/','*','+','-'};
        vector<char> Operands_Found;
        int Operand_Count = 0;
        
        for(int i = 0; i < Equation.length(); i++)
        {
            if(Equation[i] == '*' || Equation[i] == '/' || Equation[i] == '+' || Equation[i] == '-')
            {
                Operands_Found.push_back(Equation[i]);
                Operand_Count++;
            }
        }
        
        for(int i = 0; i < 4; i++)
        {
            for(int j = 0; j < Equation.length(); j++)
            {
                if(Equation[j] == Operands[i])
                {
                    if(Operand_Count > 1)
                    {
                        Simplify_Simplified_Equation(Equation, j, false);
                    }
                    else
                    {
                        Simplify_Simplified_Equation(Equation, j, true);
                    }

                    Result = to_string(LI_RI_R[2]);
                    Simplified_Equation = "";

                    for(int k = 0; k < LI_RI_R[0]; k++)
                    {
                        Simplified_Equation += Equation[k];
                    }
                    
                    Simplified_Equation += Result;
                    
                    for(int k = LI_RI_R[1] + 1; k < Equation.length(); k++)
                    {
                        Simplified_Equation += Equation[k];
                    }
                    
                    Equation = Simplified_Equation;
                    Operand_Count--;
                    j = -1;
                }
            }
        }
        cout << endl << "Result: " << Equation << endl;
    }
    
    return 0;
}