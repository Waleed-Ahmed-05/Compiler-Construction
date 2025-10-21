#include <iostream>
#include <windows.h>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

bool Initialize_Report_File(string Report_File_Directory)
{
    if(!SetCurrentDirectoryA(Report_File_Directory.c_str()))
    {
        // Setting Directory_Status to "flase" if the provied WD isn't available.
        cerr << "Error: Cannot access output directory: " << Report_File_Directory << endl;
        cerr << "Please check if the directory exists and try again." << endl;
        return false;
    }

    // Initializing Report.csv to an empty file if there is existing data in it.
    fstream File;

    File.open("Report.csv", ios::out);
    
    // Write CSV header
    File << "File Name,Line Count,Word Count,Top Common Words,Average Word Length,Vowels:Consonants" << endl;

    File.close();
    
    // Setting Directory_Status to "true" if the provied WD isn't available.
    return true;
}

vector<string> Get_File_Names(vector<string> Files)
{
    // Setting an array to work as a buffer for storing file names.
    char Buffer[128];

    // Fetching files names as output of the given command comes via simulatneous pipelining.
    FILE* File_Fetcher = _popen("dir /B", "r");

    // Extracting data from buffer and inserting it into a string vector.
    while(fgets(Buffer, sizeof(Buffer), File_Fetcher) != nullptr)
    {
        string File = Buffer;

        // Removing new line elements that are automatically added at the end of each file name like File.txt\n
        if(!File.empty() && File.back() == '\n')
        {
            File.pop_back();
        }

        Files.push_back(File);
    }

    // Closing pipeline as we are done with it.
    _pclose(File_Fetcher);

    // Returning vector with stored file names.
    return Files;
}

string Simplify_Data(string Data)
{   
    // Initializing string as variables that we absolutely don't wanna ignore.
    string Ignore_Symbols = "abcdefghijklmnopqrstuvwxyz ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    bool Symbol_Found;

    // Initializing for loop based on the length of data.
    for(int i = 0; i < Data.length(); i++)
    {
        Symbol_Found = true;
        for(int j = 0; j < Ignore_Symbols.length(); j++)
        {
            if(Data[i] == Ignore_Symbols[j])
            {
                // Setting Symbol_Found to false if the variable isn't a symbol and replacing the index of that variable with it's lowercase variation itself.
                Symbol_Found = false;
                Data[i] = tolower(Data[i]);
                break;
            }
        }

        // Checking if the symbol is found and there is an empty space in-front of it then setting it empty cause sstream does have explicit conditions for spaces between variables that need to be seperated.
        if(Symbol_Found && Data[i + 1] == ' ')
        {
            Data[i] = ' ';
        }
    }

    // Returning lowercased and symbol ridden data for further processing.
    return Data;
}

pair<vector<string>, int> Word_Manager(string Data, vector<string> Words, int Word_Counter)
{
    // Initializing local variables and a set of common words in form of an array that we wanna ignore.
    string Word;
    bool Word_Found;
    string Ignore_Common_Words[] = {"the", "a", "an", "and", "but", "or", "in", "on", "at", "to", "of", "with", "by", "for", "from", "he", "him", "his", "she", "her", "it", "its", "they", "them", "their", "is", "am", "are", "was", "were", "be", "been", "being", "have", "has", "had", "do", "does", "did", "as", "that", "this", "these", "those", "there", "here", "when", "where", "how", "why", "what", "which", "who", "whom"};
    
    // Appending data into istringstream to start the extraction process.
    istringstream iss(Data);

    while(iss >> Word)
    {
        Word_Found = false;

        for(int i = 0; i < Words.size(); i++)
        {
            if(Words[i] == Word)
            {
                // Setting Word_Found to "true" if Word is already presnet in vector.
                Word_Found = true;
                break;
            }
        }
        
        if(!Word_Found)
        {
            for(int i = 0; i < sizeof(Ignore_Common_Words) / sizeof(Ignore_Common_Words[0]); i++)
            {
                if(Ignore_Common_Words[i] == Word)
                {
                    // Setting Word_Found to "true" if the word is one of the Ignore_Common_Words.
                    Word_Found = true;
                    break;
                }
            }

            if(!Word_Found)
            {
                // Pushing data into vector if the word is neither present in the vector nor in the Ignore_Common_Words.
                Words.push_back(Word);
            }
        }

        // Adding a count of +1 for each vector count.
        Word_Counter++;
    }

    // Returning string + vector as a pair as allowed by utitity library.
    return {Words, Word_Counter};
}

vector<int> Individual_Counter(string Data, vector<string> Words, vector<int> Individual_Word_Counter)
{
    string Word;

    // Appending data into istringstream to start the counting process.
    istringstream iss(Data);
    
    while(iss >> Word)
    {
        for(int j = 0; j < Words.size(); j++)  // Fixed: changed Individual_Word_Counter.size() to Words.size()
        {
            // Checking if the word is present in simplified data and incrementing by +1 if word is found.
            if(Words[j] == Word)
            {
                Individual_Word_Counter[j]++;
            }
        }
    }

    // Returning vector containing all counts indexed data synced with words vector.
    return Individual_Word_Counter;
}

int Find_Top_N_Common_Word(int Greatest_Index, vector<int> Individual_Word_Counter)
{
    // Checking what is highest number of word and returning it's index.
    for(int j = 1; j < Individual_Word_Counter.size(); j++)
    {
        if(Individual_Word_Counter[j - 1] > Individual_Word_Counter[j] && Individual_Word_Counter[j - 1] > Individual_Word_Counter[Greatest_Index])
        {
            Greatest_Index = j - 1;
        }
        else if(Individual_Word_Counter[j] > Individual_Word_Counter[j - 1] && Individual_Word_Counter[j] > Individual_Word_Counter[Greatest_Index])
        {
            Greatest_Index = j;
        }
    }

    // Returning the index of word containing highest word count.
    return Greatest_Index;
}

string Identify_All_Top_N_Common_Words(int Greatest_Index, vector<int> Individual_Word_Counter, string Top_N_Indexes)
{
    // Identifying all the indexes based on same number of word counts as the greatest index returned by Find_Top_N_Common_Words. 
    for(int j = 0; j < Individual_Word_Counter.size(); j++)
    {
        if(Individual_Word_Counter[j] == Individual_Word_Counter[Greatest_Index])
        {
            Top_N_Indexes += to_string(j) + ", ";
        }
    } 
    // Returning Indexes of all words having the same number of repetitions.
    return Top_N_Indexes;
}

string Get_Greatest_Indexed_Variables(string Top_N_Indexes, vector<string> Words)
{
    // Initializing Local Variables for customs applcations.
    string Individual_Indexes, Indexed_Words;
    int Index_Counter = 0;

    // Storing data in Indexed_Words by extracting indexes from Top_N_Indexes.
    for(int i = 0; i < Top_N_Indexes.length(); i++)
    {
        if(Top_N_Indexes[i] != ',' && Top_N_Indexes[i] != ' ')
        {
            Individual_Indexes += Top_N_Indexes[i];
        }
        else if(!Individual_Indexes.empty())
        {
            Indexed_Words += Words[stoi(Individual_Indexes)] + ", ";
            Index_Counter++;
            Individual_Indexes = "";
        }
    }

    // Checking wether the length of indexes word isn't less, so that no exceptional or out of bound error occurs.
    if(!Indexed_Words.empty() && Indexed_Words.length() >= 2)
    {
        Indexed_Words.erase(Indexed_Words.length() - 2);
    }

    // If there are more than 1 indexes then store it in () for better visibility and understanding.
    if(Index_Counter > 1)
    {
        Indexed_Words = "(" + Indexed_Words + ")";
    }

    // Returning the string containing the words exracated using index provided.
    return Indexed_Words;
}

int Get_Average_Word_Length(string Data, int Word_Counter, int Average_World_Length)
{
    string Word;

    // Appending data into istringstream to start the extraction process.
    istringstream iss(Data);

    while(iss >> Word)
    {
        Average_World_Length += Word.length();
    }

    // Calculating average word length using the given formula.
    if (Word_Counter > 0)  // Added: prevent division by zero
    {
        Average_World_Length = Average_World_Length / Word_Counter;
    }

    // Returning the result processed.
    return Average_World_Length;
}

vector<int> Vowels_And_Consonants_Counter(string String)
{
    // Defining vector length and consonants
    vector<int> Counter(2, 0);
    char Consonants[21] ={'b', 'c', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm', 'n', 'p', 'q', 'r', 's', 't', 'v', 'w', 'x', 'y', 'z'};
    
    // Compairing vowels and consonants from the simplified data.
    for(int i = 0; i < String.length(); i++)
    {
        if(String[i] == 'a' || String[i] == 'e' || String[i] == 'i' || String[i] == 'o' || String[i] == 'u')
        {
            Counter[0]++;
        }
        else
        {
            for(int j = 0; j < 21;j++)
            {
                if(String[i] == Consonants[j])
                {
                    Counter[1]++;
                    break;
                }
            }
        }
    }

    // Returning counter vector for later use.
    return Counter;
}

void Append_File_Data(string File_Name, int No_of_lines, int No_of_words, string Indexed_Words, int Average_World_Length, int Vowels, int Consonants, string Directory)
{
    // Setting current directory to the one that must contain output/report file.
    SetCurrentDirectoryA(Directory.c_str());
    
    fstream File;

    File.open("Report.csv", ios::app);
    
    // Appending data to file in proper CSV format
    File << File_Name << "," << No_of_lines << "," << No_of_words << ",\"" << Indexed_Words << "\"," << Average_World_Length << ",\"" << Vowels << ":" << Consonants << "\"" << endl;

    File.close();
}

int main()
{
    // Initializing Local Variables for Global usage
    string Text_File_Directory, Report_File_Directory;
    vector<string> Files;
    bool Directory_Status = true;

    cout << "Enter path of file directory that you wanna parse: ";
    getline(cin,Text_File_Directory);

    cout << "Enter path of where you want the output report file: ";
    getline(cin,Report_File_Directory);

    // Checking valid directories for beginning extraction process
    Directory_Status = Initialize_Report_File(Report_File_Directory);

    if(!SetCurrentDirectoryA(Text_File_Directory.c_str()))
    {
        // Setting Directory_Status to "flase" if the provied WD isn't available
        Directory_Status = false;
        cerr << "Error: Cannot access input directory: " << Text_File_Directory << endl;
        cerr << "Please check if the directory exists and try again." << endl;
    }

    // Getting file names present in the Text_File_Directory that our program will extract data from.
    Files = Get_File_Names(Files);

    // If Directory_Status is "true" the program comtinues else the program shows an error message and stops the execution.
    if(Directory_Status)
    {
        // Initializing for loop based on the number of file names stored inside vector.
        for(int i = 0; i < Files.size(); i++)
        {
            // Setting directory to the one that contains files.
            SetCurrentDirectoryA(Text_File_Directory.c_str());

            // Initializing looped local variables that get reset after every loop/iteration
            string Line, Data, File_Name, Top_N_Indexes;
            ifstream Read_File;
            int Line_Counter = 0, Word_Counter = 0, Greatest_Index = 0, Average_World_Length = 0, Vowels = 0, Consonants = 0;
            vector<string> Words;
            vector<int> Individual_Word_Counter;

            Read_File.open(Files[i]);
            
            if (!Read_File.is_open())  // Added: check if file opened successfully
            {
                cerr << "Error: Cannot open file: " << Files[i] << endl;
                continue;
            }

            // Appending File content in a single string for flexible access.
            while(getline(Read_File, Line))
            {
                Data += Line + " ";
                Line_Counter++;
            }

            // Closing file after reading the file to avoid causing any ambiguity.
            Read_File.close();

            // Simplifying data by making all the characters lowercase and ignoring all symbols as such(, ; "" e.t.c)
            Data = Simplify_Data(Data);        

            // Using auto to automatically fetch pair of values coming out a same function.
            auto Result = Word_Manager(Data, Words, Word_Counter);
            Words = Result.first;
            Word_Counter = Result.second;
            
            // Initializing Individual_Word_Counter according to the number of words stored inside Words vector without repetition.
            Individual_Word_Counter.resize(Words.size(), 0);

            // Getting the number of counts per word inside a vector for later use.
            Individual_Word_Counter = Individual_Counter(Data, Words, Individual_Word_Counter);

            if (!Individual_Word_Counter.empty())  // Added: check if vector is not empty
            {
                // Getting the index of greatest word count in Individual_Word_Counter for later use.
                Greatest_Index = Find_Top_N_Common_Word(Greatest_Index, Individual_Word_Counter);

                // Getting all the indexes that have the same greatest word count for later use.
                Top_N_Indexes = Identify_All_Top_N_Common_Words(Greatest_Index, Individual_Word_Counter, Top_N_Indexes);
                
                // Storing the words represented by indexes provided by Top_N_Indexes.
                Top_N_Indexes = Get_Greatest_Indexed_Variables(Top_N_Indexes, Words);
            }
            
            // Storing the average length among all words.
            Average_World_Length = Get_Average_Word_Length(Data, Word_Counter, Average_World_Length);

            // Getting the number of vowels and consonants present in our simplified data.
            vector<int> vowelConsonantCount = Vowels_And_Consonants_Counter(Data);

            // Declaring data for view.
            File_Name = Files[i];
            Vowels = vowelConsonantCount[0];
            Consonants = vowelConsonantCount[1];

            // Appending data in a report file in .csv format.
            Append_File_Data(File_Name, Line_Counter, Word_Counter, Top_N_Indexes, Average_World_Length, Vowels, Consonants, Report_File_Directory);

            // Displaying brief summary for each file processed.
            cout << endl << "File name: " << Files[i] << endl << "Number of Lines: " << Line_Counter << endl << "Number of words: " << Word_Counter << endl << "Top N Common Words: " << Top_N_Indexes << endl << "Average word length: " << Average_World_Length << endl << "Vowels to Consonants ratio: " << Vowels << ":" << Consonants << endl;
        }
    }
}