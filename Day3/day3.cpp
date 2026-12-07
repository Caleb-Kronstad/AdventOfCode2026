#include <string>
#include <fstream>
#include <vector>
#include <iostream>

const std::string file_name = "input.txt";

int main()
{
    std::ifstream file(file_name);
    std::vector<std::string> lines;
    std::string line;

    if (file.is_open())
    {
        while (getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
    }
    else return -1;

    int count = 0;
    for (int i = 0; i < lines.size(); i++)
    {
        for (int j = 0; j < lines[i].size(); j++)
        {
            if (lines[i][j] == '#')
            {
                for (int r = i; r < lines.size(); r++)
                {
                    for (int c = j + 1; c < lines[r].size(); c++)
                    {
                        if (lines[r][c] == '#')
                        {
                            int dr = r - i;
                            int dc = c - j;

                            if (r + dc < lines.size() && j - dr >= 0)
                            {
                                if (lines[i + dc][j - dr] == '#' && lines[r + dc][c - dr] == '#')
                                    count++;
                            }
                        }
                    }
                }
            }
        }
    }

    std::cout << count << "\n";

    return 0;

}
