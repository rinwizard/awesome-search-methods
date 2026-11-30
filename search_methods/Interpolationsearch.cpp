#include "Interpolationsearch.h"
#include <cstddef>

using namespace std;

size_t interpolation_search(const vector<int>& data, const int& target)
{
    if (data.empty())
        return NOT_FOUND;

    size_t low = 0;
    size_t high = data.size() - 1;

    while (low <= high && target >= data[low] && target <= data[high])
    {
        if (data[low] == data[high])
            return (data[low] == target) ? low : NOT_FOUND;

        int diff_target = target - data[low];
        int diff_range = data[high] - data[low];

        size_t pos = low + static_cast<size_t>(
            static_cast<double>(high - low) * static_cast<double>(diff_target)
            / static_cast<double>(diff_range));

        if (pos > high)
            pos = high;

        if (data[pos] == target)
            return pos;

        if (data[pos] < target)
            low = pos + 1;
        else
        {
            if (pos == 0)
                break;
            high = pos - 1;
        }
    }
    return NOT_FOUND;
}
