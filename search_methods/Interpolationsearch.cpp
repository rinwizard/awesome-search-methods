#include "Interpolationsearch.h"

using namespace std;

size_t interpolation_search(const vector<int>& data, const int& target)
{
    if (data.empty())
        return NOT_FOUND;

    size_t low = 0;
    size_t high = data.size() - 1;

    // the target must lie inside [data[low], data[high]], otherwise it is not in the array
    while (low <= high && target >= data[low] && target <= data[high])
    {
        // all values in the range are equal: the formula below would divide by zero
        if (data[low] == data[high])
            return (data[low] == target) ? low : NOT_FOUND;

        int diff_target = target - data[low];
        int diff_range = data[high] - data[low];

        // expected position of the target, assuming evenly spread values
        size_t pos = low + static_cast<size_t>(
            static_cast<double>(high - low) * static_cast<double>(diff_target)
            / static_cast<double>(diff_range));

        if (pos > high)
            pos = high; // protection from rounding errors

        if (data[pos] == target)
            return pos;

        if (data[pos] < target)
            low = pos + 1;
        else
        {
            if (pos == 0)
                break; // size_t cannot go below zero
            high = pos - 1;
        }
    }
    return NOT_FOUND;
}
