#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

const std::string file_name = "input.txt";

int main()
{
    std::ifstream file(file_name);
    std::string line;
    std::vector<std::pair<int, int>> freq;

    if (file.is_open())
    {
        while (getline(file, line))
        {
            int n = std::stoi(line);
            bool found = false;

            for (auto& [num, count] : freq)
            {
                if (num == n)
                {
                    count ++;
                    found = true;
                    break;
                }
            }

            if (!found) freq.push_back({n,1});
        }

        file.close();
    }
    else return -1;

    std::sort(freq.begin(), freq.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

    size_t n = freq.size();
    int total = freq[n - 1].first * freq[n - 2].first * freq[n - 3].first;
    std::cout << total << "\n";

    return 0;
}
