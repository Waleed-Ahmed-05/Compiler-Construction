#include <iostream>
#include <vector>
#include <sstream>
#include <stack>
#include <fstream>

using namespace std;

int main()
{
    string Multiple_Productions[9] = {
                                        "program begin stmt_list end", 
                                        "stmt_list stmt ; stmt_list_tail",
                                        "stmt_list_tail stmt ; stmt_list_tail | e",
                                        "stmt id := expr | read ( id ) | write ( expr )",
                                        "expr term expr_tail",
                                        "expr_tail + term expr_tail | - term expr_tail | e",
                                        "term factor term_tail",
                                        "term_tail * factor term_tail | / factor term_tail | e",
                                        "factor id | Number | ( expr )"
                                    };    
    
    string Terminals_First_Follow[sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0])][3];
    string Single_Production, Data, Terminal, Non_Terminal, Follow_Symbol, Check, First_Symbol, First_Set, Follow_Set, First_Of_First, Word, Number;
    int Count = 0, Index, Step;
    bool Found = false, Follow_Changed, Follow_Exists, Is_Not_Terminal, Success, Reading_Alternative;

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

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        Terminals_First_Follow[i][1] = "";
    }

    bool First_Changed = true;
    int Iterations = 0;
    
    while(First_Changed && Iterations < 10)
    {
        First_Changed = false;
        
        for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
        {
            Non_Terminal = Terminals_First_Follow[i][0];
            Single_Production = Multiple_Productions[i];
            stringstream Production(Single_Production);
            
            Production >> Data;
            
            vector<string> Alternatives;
            string Current_Alternatives = "";
            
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
                string First_Symbol = "";
                Alternate >> First_Symbol;
                
                if(First_Symbol == "e")
                {
                    if(Terminals_First_Follow[i][1].find("e") == string::npos)
                    {
                        if(!Terminals_First_Follow[i][1].empty())
                        {
                            Terminals_First_Follow[i][1] += " , ";
                        }

                        Terminals_First_Follow[i][1] += "e";
                        First_Changed = true;
                    }
                }
                else
                {
                    bool is_non_terminal = false;
                    int non_term_index = -1;
                    
                    for(int j = 0; j < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); j++)
                    {
                        if(First_Symbol == Terminals_First_Follow[j][0])
                        {
                            is_non_terminal = true;
                            non_term_index = j;
                            break;
                        }
                    }
                    
                    if(is_non_terminal)
                    {
                        if(!Terminals_First_Follow[non_term_index][1].empty())
                        {
                            stringstream first_stream(Terminals_First_Follow[non_term_index][1]);
                            string symbol;
                            
                            while(first_stream >> symbol)
                            {
                                if(symbol == ",") continue;
                                
                                if(Terminals_First_Follow[i][1].find(symbol) == string::npos && symbol != "e")
                                {
                                    if(!Terminals_First_Follow[i][1].empty())
                                    {
                                        Terminals_First_Follow[i][1] += " , ";
                                    }

                                    Terminals_First_Follow[i][1] += symbol;
                                    First_Changed = true;
                                }
                            }
                        }
                    }
                    else
                    {
                        if(Terminals_First_Follow[i][1].find(First_Symbol) == string::npos)
                        {
                            if(!Terminals_First_Follow[i][1].empty())
                            {
                                Terminals_First_Follow[i][1] += " , ";
                            }

                            Terminals_First_Follow[i][1] += First_Symbol;
                            First_Changed = true;
                        }
                    }
                }
            }
        }

        Iterations++;
    }

    for(int i = 0; i < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); i++)
    {
        Single_Production = Multiple_Productions[i];
        stringstream Production(Single_Production);
        
        Production >> Data;
        
        vector<string> Alternatives;
        string Current_Alternatives = "";
        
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
            string current_symbol;
            vector<string> symbols;
            
            while(Alternate >> current_symbol)
            {
                symbols.push_back(current_symbol);
            }
            
            for(size_t j = 0; j < symbols.size(); j++)
            {
                string symbol = symbols[j];
                
                bool is_non_terminal = false;
                int non_term_index = -1;
                
                for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                {
                    if(symbol == Terminals_First_Follow[k][0])
                    {
                        is_non_terminal = true;
                        non_term_index = k;
                        break;
                    }
                }
                
                if(is_non_terminal && Terminals_First_Follow[non_term_index][1].find("e") != string::npos)
                {
                    if(j + 1 < symbols.size())
                    {
                        string next_symbol = symbols[j + 1];
                        
                        bool next_is_non_terminal = false;
                        int next_non_term_index = -1;
                        
                        for(int k = 0; k < sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]); k++)
                        {
                            if(next_symbol == Terminals_First_Follow[k][0])
                            {
                                next_is_non_terminal = true;
                                next_non_term_index = k;
                                break;
                            }
                        }
                        
                        if(next_is_non_terminal)
                        {
                            if(!Terminals_First_Follow[next_non_term_index][1].empty())
                            {
                                stringstream first_stream(Terminals_First_Follow[next_non_term_index][1]);
                                string First_Symbol;
                                
                                while(first_stream >> First_Symbol)
                                {
                                    if(First_Symbol == "," || First_Symbol == "e") continue;
                                    
                                    if(Terminals_First_Follow[i][1].find(First_Symbol) == string::npos)
                                    {
                                        if(!Terminals_First_Follow[i][1].empty())
                                        {
                                            Terminals_First_Follow[i][1] += " , ";
                                        }

                                        Terminals_First_Follow[i][1] += First_Symbol;
                                    }
                                }
                            }
                        }
                        else
                        {
                            if(Terminals_First_Follow[i][1].find(next_symbol) == string::npos)
                            {
                                if(!Terminals_First_Follow[i][1].empty())
                                {
                                    Terminals_First_Follow[i][1] += " , ";
                                }

                                Terminals_First_Follow[i][1] += next_symbol;
                            }
                        }
                    }
                }
            }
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
                                if(Data == "|")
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
                                                    if(Check == Follow_Symbol)
                                                    {
                                                        Follow_Exists = true;
                                                        break;
                                                    }
                                                }
                                                
                                                if(!Follow_Exists)
                                                {
                                                    if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                                    {
                                                        Terminals_First_Follow[i][2] += " , ";
                                                    }

                                                    Terminals_First_Follow[i][2] += Follow_Symbol;
                                                    Follow_Changed = true;
                                                }
                                            }

                                            break;
                                        }
                                    }
                                }
                                else if(Data == "e")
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
                                                    if(Check == Follow_Symbol)
                                                    {
                                                        Follow_Exists = true;
                                                        break;
                                                    }
                                                }
                                                
                                                if(!Follow_Exists)
                                                {
                                                    if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                                    {
                                                        Terminals_First_Follow[i][2] += " , ";
                                                    }

                                                    Terminals_First_Follow[i][2] += Follow_Symbol;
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
                                            if(First_Symbol == "," || First_Symbol == "e") continue;
                                            
                                            Follow_Exists = false;
                                            stringstream Current_Follow(Terminals_First_Follow[i][2]);
                                            
                                            while(Current_Follow >> Check)
                                            {
                                                if(Check == First_Symbol)
                                                {
                                                    Follow_Exists = true;
                                                    break;
                                                }
                                            }
                                            
                                            if(!Follow_Exists)
                                            {
                                                if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                                {
                                                    Terminals_First_Follow[i][2] += " , ";
                                                }

                                                Terminals_First_Follow[i][2] += First_Symbol;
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
                                                            if(Check == Follow_Symbol)
                                                            {
                                                                Follow_Exists = true;
                                                                break;
                                                            }
                                                        }
                                                        
                                                        if(!Follow_Exists)
                                                        {
                                                            if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                                            {
                                                                Terminals_First_Follow[i][2] += " , ";
                                                            }

                                                            Terminals_First_Follow[i][2] += Follow_Symbol;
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
                                            if(Check == Data)
                                            {
                                                Follow_Exists = true;
                                                break;
                                            }
                                        }
                                        
                                        if(!Follow_Exists)
                                        {
                                            if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                            {
                                                Terminals_First_Follow[i][2] += " , ";
                                            }

                                            Terminals_First_Follow[i][2] += Data;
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
                                                if(Check == Follow_Symbol)
                                                {
                                                    Follow_Exists = true;
                                                    break;
                                                }
                                            }
                                            
                                            if(!Follow_Exists)
                                            {
                                                if(!Terminals_First_Follow[i][2].empty() && Terminals_First_Follow[i][2] != "$")
                                                {
                                                    Terminals_First_Follow[i][2] += " , ";
                                                }

                                                Terminals_First_Follow[i][2] += Follow_Symbol;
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

    ofstream firstFollowFile("First_Follow_Sets_For_Pascal_Subset.csv");

    if (firstFollowFile.is_open())
    {
        firstFollowFile << "Non-Terminal,FIRST Set,FOLLOW Set\n";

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

        cout << "First and Follow sets saved to 'First_Follow_Sets_For_Pascal_Subset.csv'\n";
    }
    else
    {
        cout << "Unable to create First_Follow_Sets_For_Pascal_Subset.csv file\n";
    }

    cout << "            FIRST AND FOLLOW SETS" << endl;
    cout << "Non-Terminal\tFIRST Set\t\tFOLLOW Set" << endl;
    cout << "------------\t----------\t\t----------" << endl;

    for(int i = 0; i < sizeof(Terminals_First_Follow)/sizeof(Terminals_First_Follow[0]); i++)
    {
        cout << Terminals_First_Follow[i][0];
        
        if(Terminals_First_Follow[i][0].length() < 8)
        {
            cout << "\t\t";
        }
        else
        {
            cout << "\t";
        }
        
        cout << Terminals_First_Follow[i][1];
        
        if(Terminals_First_Follow[i][1].length() < 16)
        {
            cout << "\t\t";
        }
        else
        {
            cout << "\t";
        }
        
        cout << Terminals_First_Follow[i][2] << endl;
    }

    // Creating LL(1) parsing table using First() and Follow()

    Count = 0;
    Non_Terminal = "";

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
        Reading_Alternative = false;
        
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

    ofstream parsingTableFile("LL1_Parsing_Table_For_Pascal_Subset.csv");

    if (parsingTableFile.is_open())
    {
        for(int j = 0; j < Count; j++)
        {
            string cellContent = LL1_Parsing_Table[0][j];
            
            size_t pos;
            while ((pos = cellContent.find(",")) != string::npos) {
                cellContent.replace(pos, 1, ";");
            }
            parsingTableFile << cellContent;
            if(j < Count - 1) parsingTableFile << ",";
        }
        parsingTableFile << "\n";
        
        for(int i = 1; i < sizeof(LL1_Parsing_Table)/sizeof(LL1_Parsing_Table[0]); i++)
        {
            for(int j = 0; j < Count; j++)
            {
                string cellContent = LL1_Parsing_Table[i][j];
                if(cellContent.empty())
                {
                    cellContent = "-";
                }
                
                size_t pos;
                while ((pos = cellContent.find(",")) != string::npos) {
                    cellContent.replace(pos, 1, ";");
                }
                
                parsingTableFile << cellContent;
                if(j < Count - 1) parsingTableFile << ",";
            }
            parsingTableFile << "\n";
        }
        parsingTableFile.close();
        cout << "LL(1) Parsing Table saved to 'LL1_Parsing_Table_For_Pascal_Subset.csv'\n";
    }
    else
    {
        cout << "Unable to create LL1_Parsing_Table_For_Pascal_Subset.csv file\n";
    }

    cout << "           LL(1) PARSING TABLE" << endl;
    
    cout << "\t";

    for(int j = 1; j < Count; j++)
    {
        cout << Non_Terminal_Parsed[j-1];
        if(Non_Terminal_Parsed[j-1].length() < 8)
        {
            cout << "\t\t";
        }
        else
        {
            cout << "\t";
        }
    }

    cout << endl;

    cout << "--------";

    for(int j = 1; j < Count; j++)
    {
        cout << "--------";
        if(Non_Terminal_Parsed[j-1].length() > 7)
        {
            cout << "--------";
        }
    }

    cout << endl;

    for(int i = 1; i < sizeof(LL1_Parsing_Table)/sizeof(LL1_Parsing_Table[0]); i++)
    {
        cout << LL1_Parsing_Table[i][0] << "\t";
        
        for(int j = 1; j < Count; j++)
        {
            if(LL1_Parsing_Table[i][j] == "")
            {
                cout << "-\t\t";
            }
            else
            {
                string display = LL1_Parsing_Table[i][j];
                if(display.length() > 12)
                {
                    display = display.substr(0, 9) + "...";
                }
                
                cout << display;
                
                if(display.length() < 8)
                {
                    cout << "\t\t";
                }
                else
                {
                    cout << "\t";
                }
            }
        }

        cout << endl;
    }

    cout << "            PARSING INPUT" << endl;
    cout << "Input: begin x := 10 ; write ( x ) ; end" << endl;

    vector<string> Tokens;
    string Input_String = "begin x := 10 ; write ( x ) ; end";
    
    for(int i = 0; i < Input_String.length(); i++)
    {
        if(Input_String[i] == 'b' && i + 4 < Input_String.length() && Input_String.substr(i, 5) == "begin")
        {
            Tokens.push_back("begin");
            i += 4;
        }
        else if(Input_String[i] == 'e' && i + 2 < Input_String.length() && Input_String.substr(i, 3) == "end")
        {
            Tokens.push_back("end");
            i += 2;
        }
        else if(Input_String[i] == 'r' && i + 3 < Input_String.length() && Input_String.substr(i, 4) == "read")
        {
            Tokens.push_back("read");
            i += 3;
        }
        else if(Input_String[i] == 'w' && i + 4 < Input_String.length() && Input_String.substr(i, 5) == "write")
        {
            Tokens.push_back("write");
            i += 4;
        }
        else if(Input_String[i] == ':' && i + 1 < Input_String.length() && Input_String[i + 1] == '=')
        {
            Tokens.push_back(":=");
            i += 1;
        }
        else if(Input_String[i] == ';')
        {
            Tokens.push_back(";");
        }
        else if(Input_String[i] == '(')
        {
            Tokens.push_back("(");
        }
        else if(Input_String[i] == ')')
        {
            Tokens.push_back(")");
        }
        else if(Input_String[i] == '+')
        {
            Tokens.push_back("+");
        }
        else if(Input_String[i] == '-')
        {
            Tokens.push_back("-");
        }
        else if(Input_String[i] == '*')
        {
            Tokens.push_back("*");
        }
        else if(Input_String[i] == '/')
        {
            Tokens.push_back("/");
        }
        else if((Input_String[i] >= 'a' && Input_String[i] <= 'z') || (Input_String[i] >= 'A' && Input_String[i] <= 'Z'))
        {
            string id = "";
            while(i < Input_String.length() && ((Input_String[i] >= 'a' && Input_String[i] <= 'z') || (Input_String[i] >= 'A' && Input_String[i] <= 'Z') || (Input_String[i] >= '0' && Input_String[i] <= '9')))
            {
                id += Input_String[i];
                i++;
            }

            i--;
            Tokens.push_back("id");
        }
        else if(Input_String[i] >= '0' && Input_String[i] <= '9')
        {
            Number = "";
            while(i < Input_String.length() && (Input_String[i] >= '0' && Input_String[i] <= '9'))
            {
                Number += Input_String[i];
                i++;
            }

            i--;
            Tokens.push_back("Number");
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
    Stack.push("program");
    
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
    
    cout << "\nInitial Configuration:" << endl;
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
        
        if(Top_Stack == "$" || (Top_Stack != "program" && Top_Stack != "stmt_list" && 
           Top_Stack != "stmt_list_tail" && Top_Stack != "stmt" && Top_Stack != "expr" && 
           Top_Stack != "expr_tail" && Top_Stack != "term" && Top_Stack != "term_tail" && 
           Top_Stack != "factor"))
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
            int Number_productions = sizeof(Multiple_Productions)/sizeof(Multiple_Productions[0]);
            for(int i = 0; i < Number_productions; i++)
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