#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    string Line;
    ifstream Read_File;

    Read_File.open("Data.txt");

    cout << "Contents of provided file are as follows: " << endl;

    while(getline(Read_File, Line))
    {
        cout << Line << endl;
    }
    
    Read_File.close();

}