#include <iostream>
#include <vector>
#include <sstream>
#include <stack>
#include <fstream>

using namespace std;

int main()
{
    string Multiple_Productions[5] = {
                                        "E  T E'", 
                                        "E' + T E' | e",
                                        "T  F T'", 
                                        "T' * F T' | e", 
                                        "F  ( E ) | id"
                                    };    
    
    string Terminals_First_Follow[sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0])][3];
    string Single_Production, Data, Terminal, Non_Terminal, Follow_Symbol, Check, First_Symbol, First_Set, Follow_Set, First_Of_First, Word;
    int Count = 0, Index, Step;
    bool Found = false, Follow_Changed, Follow_Exists, Is_Not_Terminal, Success;

    // Assigning Terminals for use in First() and Follow()

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        Single_Production = Multiple_Productions[i];

        stringstream Terminal(Single_Production);
        
        while(Terminal >> Data)
        {
            Terminals_First_Follow[i][0] = Data;
            break;
        }
    }

    // Finding First() that will be used for the calculation of Follow()

    for(int i = sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]) - 1; i >= 0; i--)
    {
        Count = 0;

        Single_Production = Multiple_Productions[i];

        stringstream First(Single_Production);
        
        while(First >> Data)
        {
            if(Count == 1)
            {
                for(int j = 0; j < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); j++)
                {
                    if(Data == Terminals_First_Follow[j][0])
                    {
                        Terminals_First_Follow[i][1] = Terminals_First_Follow[j][1];
                        Found = true;
                    }
                }

                if(!Found)
                {
                    Terminals_First_Follow[i][1] = Data;
                }

                Found = false;

                while(First >> Data)
                {
                    if(Found)
                    {
                        Terminals_First_Follow[i][1] += " , ";
                        Terminals_First_Follow[i][1] += Data;
                        Found = false;
                        break;
                    }

                    if(Data == "|")
                    {
                        Found = true;
                    }
                }
            }

            Count++;
        }

    }

    for(int i = sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]) - 1; i >= 0; i--)
    {
        Count = 0;

        Single_Production = Multiple_Productions[i];

        stringstream First(Single_Production);
        
        while(First >> Data)
        {
            if(Count == 1)
            {

                for(int j = 0; j < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); j++)
                {
                    if(Data == Terminals_First_Follow[j][0])
                    {
                        Terminals_First_Follow[i][1] = Terminals_First_Follow[j][1];
                        Found = true;
                    }
                }

                if(!Found)
                {
                    Terminals_First_Follow[i][1] = Data;
                }

                Found = false;

                while(First >> Data)
                {
                    if(Found)
                    {
                        Terminals_First_Follow[i][1] += " , ";
                        Terminals_First_Follow[i][1] += Data;
                        Found = false;
                        break;
                    }

                    if(Data == "|")
                    {
                        Found = true;
                    }
                }
            }

            Count++;
        }

    }

    // Finding Follow() based on terminal values and First()

    if(Terminals_First_Follow[0][2].empty()) 
    {
        Terminals_First_Follow[0][2] = "$";
    }
    
    do 
    {
        Follow_Changed = false;
        
        for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
        {
            for(int j = 0; j < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); j++)
            {
                Count = 0;
                Single_Production = Multiple_Productions[j];

                stringstream Follow(Single_Production);

                while(Follow >> Data)
                {
                    if(Count == 0)
                    {
                        Terminal = Data;
                    }
                    else
                    {
                        if(Terminals_First_Follow[i][0] == Data)
                        {
                            Found = true;
                        }

                        if(Found)
                        {
                            streampos Position = Follow.tellg();
                            
                            if(Follow >> Data)
                            {
                                if(Data == "|" || Data == "e")
                                {
                                    for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                                    {
                                        if(Terminal == Terminals_First_Follow[k][0])
                                        {
                                            stringstream LHS_Follow(Terminals_First_Follow[k][2]);

                                            while(LHS_Follow >> Follow_Symbol)
                                            {
                                                if(Follow_Symbol == ",") 
                                                {
                                                    continue;
                                                }
                                                
                                                Follow_Exists = false;
                                                stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                                
                                                while(Current_Follow >> Check)
                                                {
                                                    if(Check == Follow_Symbol || Check == "," && Follow_Symbol == ",")
                                                    {
                                                        Follow_Exists = true;
                                                        break;
                                                    }
                                                }
                                                
                                                if(!Follow_Exists)
                                                {
                                                    if(Terminals_First_Follow[i][2].empty())
                                                    {
                                                        Terminals_First_Follow[i][2] = Follow_Symbol;
                                                    }
                                                    else if(Terminals_First_Follow[i][2] == "$")
                                                    {
                                                        Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                    }
                                                    else
                                                    {
                                                        Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                    }
                                                    Follow_Changed = true;
                                                }
                                            }

                                            break;
                                        }
                                    }
                                }
                                else
                                {
                                    Is_Not_Terminal = false;
                                    Index = -1;
                                    
                                    for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                                    {
                                        if(Data == Terminals_First_Follow[k][0])
                                        {
                                            Is_Not_Terminal = true;
                                            Index = k;
                                            break;
                                        }
                                    }
                                    
                                    if(Is_Not_Terminal)
                                    {
                                        stringstream firstStream(Terminals_First_Follow[Index][1]);
                                        
                                        while(firstStream >> First_Symbol)
                                        {
                                            if(First_Symbol == "," || First_Symbol == "e") 
                                            {
                                                continue;
                                            }
                                            
                                            Follow_Exists = false;
                                            stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                            
                                            while(Current_Follow >> Check)
                                            {
                                                if(Check == First_Symbol || Check == "," && First_Symbol == ",")
                                                {
                                                    Follow_Exists = true;
                                                    break;
                                                }
                                            }
                                            
                                            if(!Follow_Exists)
                                            {
                                                if(Terminals_First_Follow[i][2].empty())
                                                {
                                                    Terminals_First_Follow[i][2] = First_Symbol;
                                                }
                                                else if(Terminals_First_Follow[i][2] == "$")
                                                {
                                                    Terminals_First_Follow[i][2] += " , " + First_Symbol;
                                                }
                                                else
                                                {
                                                    Terminals_First_Follow[i][2] += " , " + First_Symbol;
                                                }

                                                Follow_Changed = true;
                                            }
                                        }
                                        
                                        if(Terminals_First_Follow[Index][1].find("e") != string::npos)
                                        {
                                            for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                                            {
                                                if(Terminal == Terminals_First_Follow[k][0])
                                                {
                                                    stringstream LHS_Follow(Terminals_First_Follow[k][2]);
                                                    
                                                    while(LHS_Follow >> Follow_Symbol)
                                                    {
                                                        if(Follow_Symbol == ",") continue;
                                                        
                                                        Follow_Exists = false;
                                                        stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                                        
                                                        while(Current_Follow >> Check)
                                                        {
                                                            if(Check == Follow_Symbol || Check == "," && Follow_Symbol == ",")
                                                            {
                                                                Follow_Exists = true;
                                                                break;
                                                            }
                                                        }
                                                        
                                                        if(!Follow_Exists)
                                                        {
                                                            if(Terminals_First_Follow[i][2].empty())
                                                            {
                                                                Terminals_First_Follow[i][2] = Follow_Symbol;
                                                            }
                                                            else if(Terminals_First_Follow[i][2] == "$")
                                                            {
                                                                Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                            }
                                                            else
                                                            {
                                                                Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                            }

                                                            Follow_Changed = true;
                                                        }
                                                    }

                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        Follow_Exists = false;
                                        stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                        
                                        while(Current_Follow >> Check)
                                        {
                                            if(Check == Data || Check == "," && Data == ",")
                                            {
                                                Follow_Exists = true;
                                                break;
                                            }
                                        }
                                        
                                        if(!Follow_Exists)
                                        {
                                            if(Terminals_First_Follow[i][2].empty())
                                            {
                                                Terminals_First_Follow[i][2] = Data;
                                            }
                                            else if(Terminals_First_Follow[i][2] == "$")
                                            {
                                                Terminals_First_Follow[i][2] += " , " + Data;
                                            }
                                            else
                                            {
                                                Terminals_First_Follow[i][2] += " , " + Data;
                                            }

                                            Follow_Changed = true;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                                {
                                    if(Terminal == Terminals_First_Follow[k][0])
                                    {
                                        stringstream LHS_Follow(Terminals_First_Follow[k][2]);

                                        while(LHS_Follow >> Follow_Symbol)
                                        {
                                            if(Follow_Symbol == ",") continue;
                                            
                                            Follow_Exists = false;
                                            stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                            
                                            while(Current_Follow >> Check)
                                            {
                                                if(Check == Follow_Symbol || Check == "," && Follow_Symbol == ",")
                                                {
                                                    Follow_Exists = true;
                                                    break;
                                                }
                                            }
                                            
                                            if(!Follow_Exists)
                                            {
                                                if(Terminals_First_Follow[i][2].empty())
                                                {
                                                    Terminals_First_Follow[i][2] = Follow_Symbol;
                                                }
                                                else if(Terminals_First_Follow[i][2] == "$")
                                                {
                                                    Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                }
                                                else
                                                {
                                                    Terminals_First_Follow[i][2] += " , " + Follow_Symbol;
                                                }

                                                Follow_Changed = true;
                                            }
                                        }

                                        break;
                                    }
                                }
                            }

                            Follow.seekg(Position);
                            Found = false;
                        }
                    }

                    Count++;
                }
            }
        }
        
    } 
    while(Follow_Changed);

    ofstream firstFollowFile("First_Follow_Sets_For_Simple_Expressions.csv");

    if (firstFollowFile.is_open())
    {
        firstFollowFile << "Non-Terminal,FIRST,FOLLOW\n";

        for(int i = 0; i < sizeof(Terminals_First_Follow)/sizeof(Terminals_First_Follow[0]); i++)
        {
            string first = Terminals_First_Follow[i][1];
            string follow = Terminals_First_Follow[i][2];
            
            size_t pos;
            while ((pos = first.find(", ")) != string::npos) 
            {
                first.replace(pos, 2, "; ");
            }
            while ((pos = follow.find(", ")) != string::npos) 
            {
                follow.replace(pos, 2, "; ");
            }
            
            firstFollowFile << Terminals_First_Follow[i][0] << "," << first << "," << follow << "\n";
        }

        firstFollowFile.close();

        cout << "First and Follow sets saved to 'First_Follow_Sets_For_Simple_Expressions.csv'\n";
    }
    else
    {
        cout << "Unable to create First_Follow_Sets_For_Simple_Expressions.csv file\n";
    }

    cout << "Non-T\tFIRST\tFOLLOW" << endl;

    for(int i = 0; i < sizeof(Terminals_First_Follow)/sizeof(Terminals_First_Follow[0]); i++)
    {
        for(int j = 0; j < 3; j++)
        {
            cout << Terminals_First_Follow[i][j] << "     ";
        }

        cout << endl;
    }

    // Creating LL(1) parsing table using First() and Follow()
    
    Count = 0;

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        Single_Production = Multiple_Productions[i];

        stringstream Parse(Single_Production);

        while(Parse >> Data)
        {
            Found = false;

            for(int j = 0; j < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); j++)
            {
                if(Terminals_First_Follow[j][0] == Data)
                {
                    Found = true;
                }
            }

            if(!Found)
            {
                Found = false;

                stringstream Validate(Non_Terminal);

                while(Validate >> Check)
                {
                    if(Data == Check)
                    {
                        Found = true;
                    }
                }

                if(!Found)
                {
                    if(Data != "|" && Data != "e")
                    {
                        Non_Terminal += " " + Data;
                        Count++;
                    }
                }
            }
        } 
    }

    Non_Terminal += " $";
    Count += 2;

    string LL1_Parsing_Table[sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]) + 1][Count];
    string Non_Terminal_Parsed[Count];

    stringstream NT(Non_Terminal);

    Index = 0;

    while(NT >> Data)
    {
        Non_Terminal_Parsed[Index] = Data;
        Index++;
    }

    LL1_Parsing_Table[0][0] = "-";

    for(int i = 0; i < Count; i++)
    {
        LL1_Parsing_Table[0][i + 1] = Non_Terminal_Parsed[i];
    }

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        LL1_Parsing_Table[i + 1][0] = Terminals_First_Follow[i][0];
    }

    for(int i = 1; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]) + 1; i++)
    {
        for(int j = 1; j < Count; j++)
        {
            LL1_Parsing_Table[i][j] = "";
        }
    }

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        Non_Terminal = Terminals_First_Follow[i][0];
        First_Set = Terminals_First_Follow[i][1];
        Follow_Set = Terminals_First_Follow[i][2];
        
        Single_Production = Multiple_Productions[i];
        stringstream Production(Single_Production);
        
        Production >> Data;
        
        vector<string> Alternatives;
        string Current_Alternatives = "";
        bool Reading_Alternative = false;
        
        while(Production >> Data)
        {
            if(Data == "|")
            {
                if(!Current_Alternatives.empty())
                {
                    Alternatives.push_back(Current_Alternatives);
                    Current_Alternatives = "";
                }
            }
            else
            {
                if(!Current_Alternatives.empty()) 
                {
                    Current_Alternatives += " ";
                }

                Current_Alternatives += Data;
            }
        }
        
        if(!Current_Alternatives.empty())
        {
            Alternatives.push_back(Current_Alternatives);
        }
        
        for(const auto& Alternative : Alternatives)
        {
            stringstream Alternate(Alternative);
            
            Alternate >> First_Symbol;
            
            if(First_Symbol == "e")
            {
                stringstream follow_stream(Follow_Set);
                string follow_symbol;
                
                while(follow_stream >> follow_symbol)
                {
                    if(follow_symbol == ",") 
                    {
                        continue;
                    }
                    
                    int Column = -1;

                    for(int k = 0; k < Count; k++)
                    {
                        if(Non_Terminal_Parsed[k] == follow_symbol)
                        {
                            Column = k + 1;
                            break;
                        }
                    }
                    
                    if(Column != -1)
                    {
                        LL1_Parsing_Table[i + 1][Column] = Alternative;
                    }
                }
            }
            else
            {
                bool Is_Not_Terminal = false;

                for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                {
                    if(First_Symbol == Terminals_First_Follow[k][0])
                    {
                        Is_Not_Terminal = true;
                        
                        stringstream First(Terminals_First_Follow[k][1]);
                        
                        while(First >> First_Of_First)
                        {
                            if(First_Of_First == ",") 
                            {
                                continue;
                            }
                            
                            int Column = -1;
                            
                            for(int l = 0; l < Count; l++)
                            {
                                if(Non_Terminal_Parsed[l] == First_Of_First)
                                {
                                    Column = l + 1;
                                    break;
                                }
                            }
                            
                            if(Column != -1)
                            {
                                LL1_Parsing_Table[i + 1][Column] = Alternative;
                            }
                        }

                        break;
                    }
                }
                
                if(!Is_Not_Terminal)
                {
                    int Column = -1;

                    for(int k = 0; k < Count; k++)
                    {
                        if(Non_Terminal_Parsed[k] == First_Symbol)
                        {
                            Column = k + 1;
                            break;
                        }
                    }
                    
                    if(Column != -1)
                    {
                        LL1_Parsing_Table[i + 1][Column] = Alternative;
                    }
                }
            }
        }
    }

    ofstream parsingTableFile("LL1_Parsing_Table_For_Simple_Expressions.csv");

    if (parsingTableFile.is_open())
    {
        for(int i = 0; i < sizeof(LL1_Parsing_Table)/sizeof(LL1_Parsing_Table[0]); i++)
        {
            for(int j = 0; j < Count; j++)
            {
                string cellContent = LL1_Parsing_Table[i][j];
                if(cellContent == "")
                {
                    cellContent = "-";
                }
                
                size_t pos;
                while ((pos = cellContent.find(",")) != string::npos) 
                {
                    cellContent.replace(pos, 1, ";");
                }
                
                parsingTableFile << cellContent;
                if(j < Count - 1)
                {
                    parsingTableFile << ",";
                }
            }
            parsingTableFile << "\n";
        }
        parsingTableFile.close();
        cout << "LL(1) Parsing Table saved to 'LL1_Parsing_Table_For_Simple_Expressions.csv'\n\n";
    }
    else
    {
        cout << "Unable to create LL1_Parsing_Table_For_Simple_Expressions.csv file\n";
    }

    cout << endl << "LL(1) parsing table" << endl;

    for(int i = 0; i < sizeof(LL1_Parsing_Table)/sizeof(LL1_Parsing_Table[0]); i++)
    {
        for(int j = 0; j < Count; j++)
        {
            if(LL1_Parsing_Table[i][j] == "")
            {
                cout << " - ";
            }
            else
            {
                cout << LL1_Parsing_Table[i][j] << " ";
            }
            
            if(j == 0) 
            {
                cout << "\t";
            }
            else if(LL1_Parsing_Table[i][j].length() < 8) 
            {
                cout << "\t";
            }
        }

        cout << endl;
    }

    cout << "Parsing input provided by user: id + id * id" << endl;

    vector<string> Tokens;
    string Input_String = "id + id * id";
    
    for(int i = 0; i < Input_String.length(); i++)
    {
        if(Input_String[i] == '+')
        {
            Tokens.push_back("+");
        }
        else if(Input_String[i] == '*')
        {
            Tokens.push_back("*");
        }
        else if(Input_String[i] == '(')
        {
            Tokens.push_back("(");
        }
        else if(Input_String[i] == ')')
        {
            Tokens.push_back(")");
        }
        else if(Input_String[i] == 'i' && i + 1 < Input_String.length() && Input_String[i + 1] == 'd')
        {
            Tokens.push_back("id");
            i++;
        }
    }
    
    Tokens.push_back("$");
    
    stack<string> Stack;
    stack<string> Input;
    
    for(int i = Tokens.size() - 1; i >= 0; i--)
    {
        Input.push(Tokens[i]);
    }
    
    Stack.push("$");
    Stack.push("E");
    
    auto Print_Stack = [](stack<string> s) 
    {
        stack<string> temp;
        while(!s.empty())
        {
            temp.push(s.top());
            s.pop();
        }
        
        while(!temp.empty())
        {
            cout << temp.top() << " ";
            temp.pop();
        }
    };
    
    Step = 1;
    Success = true;
    
    cout << "Initial Configuration:" << endl;
    cout << "Stack: ";

    Print_Stack(Stack);

    cout << endl;
    cout << "Input: ";
    
    Print_Stack(Input);

    cout << endl << endl;
    
    while(!Stack.empty() && !Input.empty())
    {
        string Top_Stack = Stack.top();
        string Top_Input = Input.top();
        
        cout << "Step " << Step << ":" << endl;
        cout << "  Stack: ";

        Print_Stack(Stack);
        
        cout << endl;
        cout << "  Input: ";
        
        Print_Stack(Input);
        
        cout << endl;
        cout << "  Action: ";
        
        if(Top_Stack == "$" || (Top_Stack != "E" && Top_Stack != "E'" && Top_Stack != "T" && Top_Stack != "T'" && Top_Stack != "F"))
        {
            if(Top_Stack == Top_Input)
            {
                cout << "Match and pop '" << Top_Stack << "'" << endl;

                Stack.pop();
                Input.pop();
            }
            else
            {
                Success = false;
                break;
            }
        }
        else
        {
            int Row = -1;
            for(int i = 0; i < 5; i++)
            {
                if(Terminals_First_Follow[i][0] == Top_Stack)
                {
                    Row = i + 1;
                    break;
                }
            }
            
            int Col = -1;
            for(int i = 0; i < Count; i++)
            {
                if(Non_Terminal_Parsed[i] == Top_Input)
                {
                    Col = i + 1;
                    break;
                }
            }
            
            if(Row == -1 || Col == -1 || LL1_Parsing_Table[Row][Col] == "")
            {
                Success = false;
                break;
            }
            
            string Production = LL1_Parsing_Table[Row][Col];

            cout << "Use " << Top_Stack << " -> " << Production << endl;
            
            Stack.pop();
            
            if(Production != "e")
            {
                vector<string> Symbols;
                stringstream Prod_Stream(Production);
                string Symbol;
                
                while(Prod_Stream >> Symbol)
                {
                    Symbols.push_back(Symbol);
                }
                
                for(int i = Symbols.size() - 1; i >= 0; i--)
                {
                    Stack.push(Symbols[i]);
                }
            }
        }
        
        Step++;

        cout << endl;
    }
    
    cout << "Given input is ";

    if(Success && Stack.empty() && Input.empty())
    {
        cout << "parsed by the given CFG." << endl;
    }
    else
    {
        cout << "not parsed by the given CFG." << endl;
    }
}