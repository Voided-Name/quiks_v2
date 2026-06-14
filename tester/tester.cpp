#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;
bool find_function_dependency(string buffer, vector<string> fncs, int current_index)
{
    for (int x = 0; x < current_index; x++)
    {
        if (buffer.find(fncs[x]) != string::npos)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    string buffer, buffer_2;
    vector<string> function_names, function_names_split, final_output;
    ifstream file("functions.txt");
    bool found = false, next_func = false;
    int x = 0, index_split;
    int test, index_tracker = 0;

    while (getline(file, buffer))
    {
        function_names.push_back(buffer);
    }

    file.close();

    for (const auto &entry : function_names)
    {
        index_split = entry.find(" ");
        function_names_split.push_back(entry.substr(index_split + 1));
    }

    ifstream main_file("main.txt");

    while (getline(main_file, buffer))
    {
        index_tracker++;
        int thiny_2 = main_file.peek();
        if (next_func)
        {
            buffer = buffer_2;
            next_func = false;
        }
        buffer_2 = function_names[x];
        if (x == function_names.size())
        {
            break;
        }
        if (buffer.substr(0, buffer_2.length()) == buffer_2)
        {
            x++;
            final_output.push_back(buffer_2);
            cout << index_tracker << "-";
            cout << buffer_2 << "\n";
            buffer_2 = function_names[x];

            test = main_file.tellg();
            while (getline(main_file, buffer))
            {
                index_tracker++;
                found = find_function_dependency(buffer, function_names_split, x);
                if (found)
                {
                    final_output.push_back("---" + buffer);
                    cout << index_tracker << "-";
                    cout << buffer << "\n";
                }
                if (buffer.length() >= buffer_2.length())
                {
                    if (buffer.substr(0, buffer_2.length()) == buffer_2)
                    {
                        buffer = buffer_2;
                        next_func = true;
                        break;
                    }
                }
            }
        }
    }

    cout << index_tracker;
    main_file.close();
    ofstream output_file;
    output_file.open("output.txt");

    for (const auto &entry : final_output)
    {
        output_file << entry << "\n";
    }

    output_file.close();
}
