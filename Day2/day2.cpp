#include <string>
#include <fstream>
#include <array>
#include <iostream>

const std::string file_name = "input.txt";

int main()
{
    std::ifstream file(file_name);
    std::string line_of_letters;
    std::string repeated = "roygbv";

    if (file.is_open())
    {
        getline(file, line_of_letters);
        file.close();
    }
    else return -1;

    int long count = 0;
    int current = 0;
    int remaining = line_of_letters.size();

    std::array<int, 6> counts = {0, 0, 0, 0, 0, 0};
    for (int i = 0; i < line_of_letters.size(); i++)
    {
        counts[repeated.find(line_of_letters[i])]++;
    }

    while (remaining > 0)
    {
        for (int step = 0; step < 6; step++)
        {
            int candidate = (current - step + 6) % 6;
            if (counts[candidate] > 0)
            {
                count += 6 - step;
                counts[candidate]--;
                current = candidate;
                remaining--;
                break;
            }
        }
    }

    std::cout << count << "\n";

    return 0;

}
