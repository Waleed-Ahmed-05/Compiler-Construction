#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

// Global flags for controlling buffer states and halting the program
bool Filled_BufferA = false, Filled_BufferB = false, Halt_Program = false;

// Mutexes for thread synchronization: one for output (cout) and one for buffer state flags
mutex cout_mutex, flag_mutex;

/*
    Function: Add_Data_To_Buffers
    ---------------------------------
    Reads user input line-by-line and fills two alternating character buffers (BufferA and BufferB).
    Once a buffer is full, it sets a flag (Filled_BufferA or Filled_BufferB) to indicate it’s ready for processing.
    The function runs continuously until the user types "###END###".

    Parameters:
        BufferA, BufferB - character arrays acting as temporary storage buffers.
        Buffer_Size - size limit for each buffer.
*/
void Add_Data_To_Buffers(char BufferA[], char BufferB[], int Buffer_Size)
{
    string Source_Code;               // Stores each line of user input
    int Buffer_Size_01 = 0, Buffer_Size_02 = 0;  // Track current fill index for each buffer

    while(!Halt_Program)
    {
        {
            // Lock cout to avoid interleaved output from multiple threads
            lock_guard<mutex> lock(cout_mutex);
            cout << "-> ";
        }

        // Read a complete line of input from user
        getline(cin, Source_Code);

        // If user enters the termination keyword, stop the loop
        if(Source_Code == "###END###")
        {
            Halt_Program = true;
        }
        else
        {
            // Fill data into available buffers character by character
            for(int i = 0; i < Source_Code.length(); i++)
            {
                // Fill BufferA if it’s not yet full and not marked as filled
                if(Buffer_Size_01 < Buffer_Size && !Filled_BufferA)
                {
                    BufferA[Buffer_Size_01] = Source_Code[i];
                    Buffer_Size_01++;
                }
                // Else, fill BufferB if available
                else if(Buffer_Size_02 < Buffer_Size && !Filled_BufferB)
                {
                    BufferB[Buffer_Size_02] = Source_Code[i];
                    Buffer_Size_02++;
                }

                // If BufferA becomes full, mark it as ready for processing
                if(Buffer_Size_01 >= Buffer_Size && !Filled_BufferA)
                {
                    lock_guard<mutex> lock(flag_mutex);
                    Filled_BufferA = true;
                    Buffer_Size_02 = 0;  // Reset the secondary buffer index
                }
                // If BufferB becomes full, mark it as ready for processing
                else if(Buffer_Size_02 >= Buffer_Size && !Filled_BufferB)
                {
                    lock_guard<mutex> lock(flag_mutex);
                    Filled_BufferB = true;
                    Buffer_Size_01 = 0;  // Reset the primary buffer index
                }
            }

            // Add newline at end of input if space allows (for better word parsing)
            if(Buffer_Size_01 < Buffer_Size && !Filled_BufferA)
            {
                BufferA[Buffer_Size_01] = '\n';
                Buffer_Size_01++;
            }
            else if(Buffer_Size_02 < Buffer_Size && !Filled_BufferB)
            {
                BufferB[Buffer_Size_02] = '\n';
                Buffer_Size_02++;
            }
        }
    }
}

/*
    Function: Process_Data_In_Buffers
    ---------------------------------
    Monitors both buffers (A and B) and processes the content whenever a buffer is marked as filled.
    The function extracts words separated by spaces or newlines and prints them out.
    After processing, it clears the buffer and resets its filled flag.

    Parameters:
        BufferA, BufferB - character arrays containing text data to be processed.
        Buffer_Size - maximum number of characters per buffer.
*/
void Process_Data_In_Buffers(char BufferA[], char BufferB[], int Buffer_Size)
{
    while(!Halt_Program)
    {
        string Word = "";  // Temporary string to store each extracted word

        // Lock flag mutex to check buffer states safely
        lock_guard<mutex> lock(flag_mutex);

        // --- Processing for BufferA ---
        if(Filled_BufferA)
        {
            lock_guard<mutex> lock_cout(cout_mutex);
            cout << "Words processed by BufferA are: ";

            // Traverse characters and extract words
            for(int i = 0; i < Buffer_Size; i++)
            {
                if(BufferA[i] != ' ' && BufferA[i] != '\n' && BufferA[i] != 0)
                {
                    Word += BufferA[i];
                }
                else if(!Word.empty())
                {
                    // Print the extracted word
                    cout << Word;
                    Word = "";
                    
                    // Add comma separator between words
                    if(i < Buffer_Size - 1 && BufferA[i + 1] != 0)
                    {
                        cout << ", ";
                    }
                }
            }

            // Print any remaining word
            if(!Word.empty())
            {
                cout << Word;
            }

            // Reset buffer state after processing
            Filled_BufferA = false;

            // Clear the buffer content
            for(int i = 0; i < Buffer_Size; i++) 
            {
                BufferA[i] = 0;
            }

            cout << endl;
        }

        // --- Processing for BufferB ---
        else if(Filled_BufferB)
        {
            lock_guard<mutex> lock_cout(cout_mutex);
            cout << "Words processed by BufferB are: ";
            
            for(int i = 0; i < Buffer_Size; i++)
            {
                if(BufferB[i] != ' ' && BufferB[i] != '\n' && BufferB[i] != 0)
                {
                    Word += BufferB[i];
                }
                else if(!Word.empty())
                {
                    cout << Word;
                    Word = "";

                    if(i < Buffer_Size - 1 && BufferB[i + 1] != 0)
                    {
                        cout << ", ";
                    }
                }
            }

            if(!Word.empty())
            {
                cout << Word;
            }

            Filled_BufferB = false;

            for(int i = 0; i < Buffer_Size; i++) 
            {
                BufferB[i] = 0;
            }

            cout << endl;
        }
    }
}

/*
    Function: main
    ----------------
    Entry point of the program.
    Initializes buffers, displays instructions, and launches two threads:
        1. One thread for adding data to buffers.
        2. Another for processing data from buffers.
    Both threads run concurrently, demonstrating multithreaded producer-consumer behavior.
*/
int main()
{
    const int Buffer_Size = 100;                  // Maximum buffer capacity
    char BufferA[Buffer_Size] = {0}, BufferB[Buffer_Size] = {0};  // Initialize both buffers to zero
    
    cout << "-----Enter Source Code below to begin Multithreading & Buffering-----" << endl << "              Type \"###END###\" to finish giving input" << endl << endl;

    // Create producer thread (handles user input and fills buffers)
    thread Fill_Buffers(Add_Data_To_Buffers, BufferA, BufferB, Buffer_Size);
    
    // Create consumer thread (handles word extraction and output)
    thread Process_Buffers(Process_Data_In_Buffers, BufferA, BufferB, Buffer_Size);

    // Wait for both threads to complete before exiting
    Fill_Buffers.join();
    Process_Buffers.join();
}