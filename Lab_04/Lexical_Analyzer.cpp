#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <thread>
#include <mutex>

using namespace std;

// Global synchronization variables for multi-threaded buffer management
mutex Buffer_Mutex;        // Protects buffer state variables
mutex Output_Mutex;        // Protects console and file output

// Buffer state flags for producer-consumer pattern
bool Filled_BufferA = false, Filled_BufferB = false, 
     Finished_Reading_File = false, Finished_Processing_File = false;

/**
 * Checks if a token represents a valid integer literal
 * @param Token: The string token to check
 * @return: True if token is a valid integer, false otherwise
 */
bool Is_Integer(string Token)
{
    int Integer;
    istringstream iss(Token);
    // Attempt to parse as integer and check if entire string was consumed
    return (iss >> Integer) && (iss.eof());
}

/**
 * Checks if a token represents a valid float literal
 * @param Token: The string token to check
 * @return: True if token is a valid float, false otherwise
 */
bool Is_Float(string Token)
{
    float Float;
    istringstream iss(Token);
    // Attempt to parse as float and check if entire string was consumed
    return (iss >> Float) && (iss.eof());
}

/**
 * Performs lexical analysis on tokens and outputs to console and file
 * Identifies tokens as: preprocessor directives, string literals, 
 * integer/float literals, keywords, symbols, operators, and identifiers
 * @param Individual_Tokens: Vector of tokens to analyze
 */
void Lexical_Analyzer_Traditional(vector<string> Individual_Tokens)
{
    lock_guard<mutex> output_lock(Output_Mutex);  // Thread-safe output

    // Token category definitions
    string Keywords[] = {   "using", "namespace", "int", "cout", "cin", "float", "bool", "return", "endl",
                            "program", "var", "end", "integer", "begin"};  // C++ and Pascal keywords

    char Symbols[] = {';', ',', ':', '.'};  // Single-character symbols

    string Operators[] = {"<<", ">>", "+", "-", "/", "*", "=", "<", ">", "<=", ">=", "==", "!=", "++", "--", "&&", "||", "+=", "*=", ":="};  // Multi-character operators

    char Parenthesis[] = {'(', ')', '{', '}', '[', ']'};  // Brackets and parentheses

    // Process each token in the vector
    for(int i = 0; i < Individual_Tokens.size();i++)
    {
        string Token = Individual_Tokens[i];
        bool Token_Category_Found = false;

        // Check for preprocessor directives (C++ specific)
        if(Token[0] == '#')
        {
            cout << "<preprocessor, " << Token << ">\n<directive, " << Individual_Tokens[i + 1] << Individual_Tokens[i + 2] << Individual_Tokens[i + 3] << ">\n";
            Token_Category_Found = true;
            i += 3;  // Skip the next 3 tokens (assumed to be part of directive)
        }
        // Check for double-quoted string literals (C++ style)
        else if(Token[0] == '"')
        {
            cout << "<string_literal, " << Token << " ";

            // Handle multi-token string literals by concatenating until closing quote
            for(int j = i + 1; j < Individual_Tokens.size(); j++)
            {
                Token = Individual_Tokens[j];
                cout << Token << " ";

                if(Token[Token.length() - 1] == '"')
                {
                    i = j;  // Skip all tokens that were part of this string
                    break;
                }
            }

            cout << ">\n";
            Token_Category_Found = true;
        }
        // Check for single-quoted string literals (Pascal style)
        else if(Token[0] == '\'')
        {
            cout << "<string_literal, " << Token << " ";

            // Handle multi-token string literals by concatenating until closing quote
            for(int j = i + 1; j < Individual_Tokens.size(); j++)
            {
                Token = Individual_Tokens[j];
                cout << Token << " ";

                if(Token[Token.length() - 1] == '\'')
                {
                    i = j;  // Skip all tokens that were part of this string
                    break;
                }
            }

            cout << ">\n";
            Token_Category_Found = true;
        }
        // Check for integer literals
        else if(Is_Integer(Token))
        {
            cout << "<integer_literal, " << Individual_Tokens[i] << ">\n";
            Token_Category_Found = true;
        }
        // Check for float literals
        else if(Is_Float(Token))
        {
            cout << "<float_literal, " << Individual_Tokens[i] << ">\n";
            Token_Category_Found = true;
        }
        // If not a literal, check other token categories
        else if(!Token_Category_Found)
        {
            // Check if token is a keyword
            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Keywords) / sizeof(Keywords[0])); j++)
                {
                    if(Token == Keywords[j])
                    {
                        cout << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            // Check if token is a single-character symbol
            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Symbols) / sizeof(Symbols[0])); j++)
                {
                    if(Token[0] == Symbols[j])
                    {
                        cout << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            // Check if token is an operator
            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Operators) / sizeof(Operators[0])); j++)
                {
                    if(Token == Operators[j])
                    {
                        cout << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            // Check if token is a parenthesis/bracket
            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Parenthesis) / sizeof(Parenthesis[0])); j++)
                {
                    if(Token[0] == Parenthesis[j])
                    {
                        cout << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }
            
            // If no category found, treat as identifier
            if(!Token_Category_Found)
            {
                cout << "<id, " << Token << ">\n";
            }
        }
    }

    // Write the same analysis to file for persistence
    ofstream File("Lexical_Analysis.txt", ios::app);

    // Repeat the same token classification logic for file output
    for(int i = 0; i < Individual_Tokens.size();i++)
    {
        string Token = Individual_Tokens[i];
        bool Token_Category_Found = false;

        if(Token[0] == '#')
        {
            File << "<preprocessor, " << Token << ">\n<directive, " << Individual_Tokens[i + 1] << Individual_Tokens[i + 2] << Individual_Tokens[i + 3] << ">\n";
            Token_Category_Found = true;
            i += 3;
        }
        else if(Token[0] == '"')
        {
            File << "<string_literal, " << Token << " ";

            for(int j = i + 1; j < Individual_Tokens.size(); j++)
            {
                Token = Individual_Tokens[j];
                File << Token << " ";

                if(Token[Token.length() - 1] == '"')
                {
                    i = j;
                    break;
                }
            }

            File << ">\n";
            Token_Category_Found = true;
        }
        else if(Token[0] == '\'')
        {
            File << "<string_literal, " << Token << " ";

            for(int j = i + 1; j < Individual_Tokens.size(); j++)
            {
                Token = Individual_Tokens[j];
                File << Token << " ";

                if(Token[Token.length() - 1] == '\'')
                {
                    i = j;
                    break;
                }
            }

            File << ">\n";
            Token_Category_Found = true;
        }
        else if(Is_Integer(Token))
        {
            File << "<integer_literal, " << Individual_Tokens[i] << ">\n";
            Token_Category_Found = true;
        }
        else if(Is_Float(Token))
        {
            File << "<float_literal, " << Individual_Tokens[i] << ">\n";
            Token_Category_Found = true;
        }
        else if(!Token_Category_Found)
        {
            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Keywords) / sizeof(Keywords[0])); j++)
                {
                    if(Token == Keywords[j])
                    {
                        File << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Symbols) / sizeof(Symbols[0])); j++)
                {
                    if(Token[0] == Symbols[j])
                    {
                        File << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Operators) / sizeof(Operators[0])); j++)
                {
                    if(Token == Operators[j])
                    {
                        File << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }

            if(!Token_Category_Found)
            {
                for(int j = 0; j < (sizeof(Parenthesis) / sizeof(Parenthesis[0])); j++)
                {
                    if(Token[0] == Parenthesis[j])
                    {
                        File << "<" << Token << ">\n";
                        Token_Category_Found = true;
                        break;
                    }
                }
            }
            
            if(!Token_Category_Found)
            {
                File << "<id, " << Token << ">\n";
            }
        }
    }

    File.close();  // Ensure file is properly closed
}

/**
 * Tokenizer function - consumer thread that processes buffers and splits into tokens
 * Uses double-buffering to process data while other buffer is being filled
 * @param BufferA: First buffer for data
 * @param BufferB: Second buffer for data  
 * @param Buffer_Size: Size of each buffer
 */
void Tokenizer(char BufferA[], char BufferB[], int Buffer_Size)
{
    string Equation, Token, Token_Division, Seperate_01, Seperate_02;
    vector<string> Individual_Tokens, Seperated_Tokens;
    
    // All possible separators and operators for token splitting
    const string Seperator[] = {"<<", ">>", "<=", ">=", "==", "!=", "&&", "!|", "+=", "*=", ":=",
                                ";", ",", "=", "<", ">", ":", ".", 
                                "(", ")", "{", "}", "[", "]",
                                "+", "-", "/", "*"};

    // Main tokenizer loop - runs until all processing is complete
    while(true)
    {
        // Thread-safe access to buffer state variables
        bool Local_Filled_BufferA, Local_Filled_BufferB, Local_Finished_Reading_File, Local_Finished_Processing_File;
        {
            lock_guard<mutex> lock(Buffer_Mutex);
            Local_Filled_BufferA = Filled_BufferA;
            Local_Filled_BufferB = Filled_BufferB;
            Local_Finished_Reading_File = Finished_Reading_File;
            Local_Finished_Processing_File = Finished_Processing_File;
        }

        // Exit condition: all processing complete
        if(Local_Finished_Processing_File)
        {
            break;
        }

        // Wait if no data is available yet
        if(!Local_Filled_BufferA && !Local_Filled_BufferB && !Local_Finished_Reading_File)
        {
            this_thread::sleep_for(chrono::milliseconds(1));
            continue;
        }

        // Clear containers for new data
        Individual_Tokens.clear();
        Seperated_Tokens.clear();
        Equation.clear();

        // Process Buffer A if available
        if(Local_Filled_BufferA)
        {
            Equation = BufferA;
            
            // Clear buffer after reading
            for(int i = 0; i < Buffer_Size; i++)
            {
                BufferA[i] = '\0';
            }

            // Mark buffer as available for writing
            lock_guard<mutex> lock(Buffer_Mutex);
            Filled_BufferA = false;
        }
        // Process Buffer B if available
        else if(Local_Filled_BufferB)
        {
            Equation = BufferB;
            
            // Clear buffer after reading
            for(int i = 0; i < Buffer_Size; i++)
            {
                BufferB[i] = '\0';
            }

            // Mark buffer as available for writing
            lock_guard<mutex> lock(Buffer_Mutex);
            Filled_BufferB = false;
        }
        // Handle end of file condition
        else if(Local_Finished_Reading_File)
        {
            lock_guard<mutex> lock(Buffer_Mutex);
            Finished_Processing_File = true;
            continue;
        }

        // Skip if no equation to process
        if(Equation.empty())
        {
            continue;
        }

        // Initial tokenization: split by whitespace
        istringstream iss(Equation);
        while (iss >> Token)
        {
            Individual_Tokens.push_back(Token);
        }

        // Secondary tokenization: split tokens at operator boundaries
        for(int i = 0; i < Individual_Tokens.size(); i++)
        {
            Token = Individual_Tokens[i];
            Token_Division = "";
            bool Found_Seperate_01 = false, Found_Seperate_02 = false;

            // Process each character in the token
            for(int j = 1; j <= Token.length(); j++)
            {
                Seperate_01 = Token[j - 1];  // Single character

                if(j < Token.length())
                {
                    Seperate_02 = Seperate_01;
                    Seperate_02 += Token[j];  // Two-character sequence
                }
                else
                {
                    Seperate_02 = "";
                }
                                
                // Special handling for float literals - don't split decimal points
                if(Seperate_01 == "." && !Token_Division.empty() && isdigit(Token_Division[0]) && j < Token.length() && isdigit(Token[j]))
                {
                    Token_Division += Seperate_01;  // Keep decimal point with number
                    continue;
                }
                
                // Check if current character(s) match any separators
                for(int k = 0; k < (sizeof(Seperator) / sizeof(Seperator[0])); k++)
                {
                    if(Seperate_01 == Seperator[k])
                    {
                        Found_Seperate_01 = true;
                        break;
                    }
                    else if(Seperate_02 == Seperator[k])
                    {
                        Found_Seperate_02 = true;
                        break;
                    }
                }

                // Handle single-character separator
                if(Found_Seperate_01)
                {
                    if(!Token_Division.empty())
                    {
                        Seperated_Tokens.push_back(Token_Division);
                    }

                    Seperated_Tokens.push_back(Seperate_01);

                    Token_Division = "";
                    Found_Seperate_01 = false;
                }
                // Handle two-character operator
                else if(Found_Seperate_02)
                {
                    if(!Token_Division.empty())
                    {
                        Seperated_Tokens.push_back(Token_Division);
                    }

                    Seperated_Tokens.push_back(Seperate_02);

                    Token_Division = "";
                    Found_Seperate_02 = false;
                    j++;  // Skip next character since we processed two
                }
                // Accumulate characters for current token
                else
                {
                    Token_Division += Seperate_01;
                }           
            }

            // Add any remaining token division
            if(!Token_Division.empty())
            {
                Seperated_Tokens.push_back(Token_Division);
            }
        }
        
        // Replace original tokens with separated tokens
        Individual_Tokens = Seperated_Tokens;

        // Send tokens to lexical analyzer
        Lexical_Analyzer_Traditional(Individual_Tokens);
    }
}

/**
 * File reader function - producer thread that reads and preprocesses source code
 * Removes comments and fills buffers with clean code
 * @param BufferA: First buffer to fill
 * @param BufferB: Second buffer to fill
 * @param Buffer_Size: Size of each buffer
 */
void Read_File(char BufferA[], char BufferB[], int Buffer_Size)
{
    string Line, Line_Without_Comments, Cleaned_Code = "";
    bool Multiline_Comment_Found = false, Line_Has_Content;
    int Buffer_Size_01 = 0, Buffer_Size_02 = 0;
    string current_line = "";

    ifstream Read_File;
    Read_File.open("File.txt");  // Open source code file

    // Read file line by line
    while(getline(Read_File, Line))
    {
        Line_Without_Comments = "";
        Line_Has_Content = false;
        
        // Process each character in line to remove comments
        for(int i = 0; i < Line.length(); i++)
        {
            // Check for single-line comments
            if(i + 1 < Line.length() && Line[i] == '/' && Line[i + 1] == '/')
            {
                break;  // Skip rest of line
            }
            // Check for start of multi-line comment
            else if(i + 1 < Line.length() && Line[i] == '/' && Line[i + 1] == '*' && !Multiline_Comment_Found)
            {
                Multiline_Comment_Found = true;
                i++;  // Skip next character
            }
            // Check for end of multi-line comment
            else if(i + 1 < Line.length() && Line[i] == '*' && Line[i + 1] == '/' && Multiline_Comment_Found)
            {
                Multiline_Comment_Found = false;
                i++;  // Skip next character
            }
            // Add non-comment characters to clean line
            else if(!Multiline_Comment_Found)
            {
                Line_Without_Comments += Line[i];

                if(!isspace(Line[i])) 
                {
                    Line_Has_Content = true;  // Track if line has actual code
                }
            }
        }
        
        // Process line if it contains code (not just whitespace/comments)
        if(Line_Has_Content)
        {
            Cleaned_Code += Line_Without_Comments;
            Cleaned_Code += "\n";

            string Process_Current_Clean_Code = Line_Without_Comments + "\n";
            
            // Fill buffers with clean code characters
            for(int i = 0; i < Process_Current_Clean_Code.length(); i++)
            {
                char Individual_Character = Process_Current_Clean_Code[i];
                
                // Fill Buffer A if available and has space
                if(Buffer_Size_01 < Buffer_Size && !Filled_BufferA)
                {
                    // Check if remaining line fits in current buffer
                    if(Buffer_Size_01 + (Process_Current_Clean_Code.length() - i) <= Buffer_Size)
                    {
                        BufferA[Buffer_Size_01] = Individual_Character;
                        Buffer_Size_01++;
                    }
                    else
                    {
                        // Switch to other buffer if not enough space
                        lock_guard<mutex> lock(Buffer_Mutex);
                        Filled_BufferA = true;
                        Buffer_Size_02 = 0;
                        i--;  // Reprocess this character
                        continue;
                    }
                    
                    // Mark buffer as full if reached capacity
                    if(Buffer_Size_01 >= Buffer_Size)
                    {
                        lock_guard<mutex> lock(Buffer_Mutex);
                        Filled_BufferA = true;
                        Buffer_Size_02 = 0;
                    }
                }
                // Fill Buffer B if available and has space
                else if(Buffer_Size_02 < Buffer_Size && !Filled_BufferB)
                {
                    // Check if remaining line fits in current buffer
                    if(Buffer_Size_02 + (Process_Current_Clean_Code.length() - i) <= Buffer_Size)
                    {
                        BufferB[Buffer_Size_02] = Individual_Character;
                        Buffer_Size_02++;
                    }
                    else
                    {
                        // Wait for other buffer to be processed
                        lock_guard<mutex> lock(Buffer_Mutex);
                        Filled_BufferB = true;
                        i--;  // Reprocess this character
                        continue;
                    }
                    
                    // Mark buffer as full if reached capacity
                    if(Buffer_Size_02 >= Buffer_Size)
                    {
                        lock_guard<mutex> lock(Buffer_Mutex);
                        Filled_BufferB = true;
                        Buffer_Size_01 = 0;
                    }
                }
                // Both buffers full - wait for processing
                else
                {
                    while(Filled_BufferA && Filled_BufferB)
                    {
                        this_thread::sleep_for(chrono::milliseconds(1));  // Brief yield
                    }
                    
                    i--;  // Reprocess this character
                }
            }
        }
    }
    
    Read_File.close();  // Close input file

    // Mark any partially filled buffers as ready for processing
    if(Buffer_Size_01 > 0 && !Filled_BufferA) 
    {
        lock_guard<mutex> lock(Buffer_Mutex);
        Filled_BufferA = true;
    }

    if(Buffer_Size_02 > 0 && !Filled_BufferB) 
    {
        lock_guard<mutex> lock(Buffer_Mutex);
        Filled_BufferB = true;
    }

    // Signal that file reading is complete
    lock_guard<mutex> lock(Buffer_Mutex);
    Finished_Reading_File = true;
}

/**
 * Main function - sets up and coordinates producer-consumer threads
 * Implements double-buffering for efficient concurrent processing
 */
int main()
{
    const int Buffer_Size = 100;  // Size of each buffer
    char BufferA[Buffer_Size] = {0}, BufferB[Buffer_Size] = {0};  // Double buffers

    // Clear output file at program start
    ofstream clear_file("Lexical_Analysis.txt");
    clear_file.close();

    // Create producer thread (file reader) and consumer thread (tokenizer)
    thread Fill_Buffers(Read_File, BufferA, BufferB, Buffer_Size);
    thread Process_Buffers(Tokenizer, BufferA, BufferB, Buffer_Size);

    // Wait for both threads to complete
    Fill_Buffers.join();
    Process_Buffers.join();
}